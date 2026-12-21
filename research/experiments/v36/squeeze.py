"""Shorten selected local identifiers, using verified macro expansion for library names.

The output must have exactly the original C++ tokens under the inverse substitution.
This is deliberately limited to the syntax used in the routing solver.
"""

import collections
import itertools
import json
from pathlib import Path
import re
import string
import sys
from pack import compact

PRIVATE = set(
    """
ANC_BS ANC_W BADA BADN BEST BESTV BEST_F DESC_BS INV_B LinkHistory Mask Move PIN POUT
PREF PREFN Priority QG_EST Qsum Reject State Trellis WindowPenalty accepted activeP
adapt advice0 alpha alpha0 applyBlock applyMove applySwap arrivals assignment attempt
avail available bPrice baseNoise bestLast bestSeedCost bestSeedF bestU bestV bestVal
bias bits bound budgetPhase canBeAdj candidate capRange carry caution ceiling cells
center chain chainStep chance changed changes cheapest choice choices closeWindows
coalBwd coalFwd coalP coins combined considerRoute control cooldown cost costTerm
costWeight counts coverBound crossVal crossed cutbin cycleCoverPath deadline degree
delta deltaBlock deltaF deltaSwap depth desc dest diff dlogqFast dueOrder earliest
early edgePrices edgeScale eligible entry estimateT0 feasibleSamples feasibleMove
fraction frontierSearch fullCost fullGE fullGEi gammaX grantW initialExtraPrice
intrinsic invQ invQG invT invDur isAnc iters junction last layers limit limitR
linear mainPass maxBlock memory0 multiplier nextK nShift observed oldKey oldscore
pairCuts penalty polish pivot precedenceBlock precedenceSwap prefDir preferred prefix
prepareIncoming pressure prevDepth price prior propagateWindows propose pruneR
ranking readInt readMilli readReal rebuild recent recovery refreshBad remCount remain
repairToward rerank restart scale scheduleBy scoreF seeds selected shock shortlist
sidneyOrder skipWs slope slotPrices slotsQ smallSearch smithRatio smithWithin soft
solveLinear sourceSide spread startCredit stepK stopsoft strength stride suffix syncGE
tableQ tables target timeoutR tokens total trust units updateCoalitions validOrder
valuePrice visits wEdge weightR width visits advice0 original incoming occupied
arrival firstSeen priorHit response periods switched turnover movement novelty
expose projected signature expansion freecount variety preference working charge
displace counts origin extension success travels motion position deadline chosen
exposed covered transitions sampleCount activation
""".split()
)
# No raw strings, block comments, token pasting, multiline directives or user-defined literals.
TOKEN = re.compile(
    r""""(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*'|//[^\n]*|[a-zA-Z_]\w*|(?:\d|\.\d)(?:[eEpP][+\-]|\w|\.)*|<=>|<<=|>>=|\.\.\.|->\*|::|\.\*|->|\+\+|--|<<|>>|&&|\|\||==|!=|<=|>=|[+\-*/%^&|]=|[^\s]"""
)


def lex(body):
    return [w for w in TOKEN.findall(body) if not w.startswith("//")]


def render(tags):
    parts = []
    last = ""
    length = 0
    for w in tags:
        if length > 2500:
            parts.append("\n")
            length = 0
            last = ""
        # Separate numeric/word tokens and avoid making a compound symbol by accident.
        if last and (
            ((last[-1].isalnum() or last[-1] in '._"') and (w[0].isalnum() or w[0] in '._"'))
            or (
                last[-1] + w[0]
                in (
                    "/*",
                    "//",
                    "++",
                    "--",
                    "->",
                    "::",
                    ">>",
                    "<<",
                    "==",
                    "!=",
                    "<=",
                    ">=",
                    "&&",
                    "||",
                    ".*",
                    "+=",
                    "-=",
                    "*=",
                    "/=",
                    "%=",
                    "^=",
                    "&=",
                    "|=",
                )
            )
        ):
            parts.append(" ")
            length += 1
        parts.append(w)
        last = w
        length += len(w)
    return "".join(parts) + "\n"


def build(source, goal=64600):
    mark = source.index("struct RNG")
    if "#" in source[mark:] or "/*" in source[mark:]:
        raise ValueError("Unrecognized preprocessor directive or comment")
    header = compact(source[:mark])
    raw = lex(source[mark:])
    count = collections.Counter(x for x in raw if x.isidentifier())
    taken = set(count) | set(lex(header)) | set("if or do as id lt le eq is no ne".split())
    names = [
        a + b
        for a, b in itertools.product("ZXVYUWTSKJQLF", string.ascii_letters + string.digits)
        if a + b not in taken
    ]
    saving = {
        k: (len(k) - 2) * n - (0 if k in PRIVATE else 14 + len(k))
        for k, n in count.items()
        if not k.startswith("_") and k != "main"
    }
    order = sorted(saving, key=lambda k: (-saving[k], k))
    short = {}
    size = len(header) + header.count("\n") + len(render(raw)) + 35
    for word in order:
        if saving[word] <= 0 or size <= goal:
            break
        short[word] = names[len(short)]
        size -= saving[word]
    macros = "".join("#define " + x + " " + k + "\n" for k, x in short.items() if k not in PRIVATE)
    text = render([short.get(k, k) for k in raw])
    undo = {v: k for k, v in short.items()}
    recovered = [undo.get(k, k) for k in lex(text)]
    if recovered != raw:
        j = next(
            (j for j, (x, y) in enumerate(zip(raw, recovered)) if x != y), min(len(raw), len(recovered))
        )
        raise ValueError((raw[j - 6 : j + 5], recovered[j - 6 : j + 5]))
    result = header + macros + text
    size = len(result.encode()) + result.count("\n")
    print(
        "LF, newlines, CRLF, local names, macros",
        len(result.encode()),
        result.count("\n"),
        size,
        len(set(short) & PRIVATE),
        macros.count("\n"),
    )
    if size > 65536:
        raise ValueError("exceeds source limit")
    return result, undo


if __name__ == "__main__":
    source = Path(sys.argv[1])
    output = Path(sys.argv[2])
    c, index = build(source.read_text(), int(sys.argv[3]) if len(sys.argv) > 3 else 64600)
    output.write_text(c)
    output.with_suffix(".map.json").write_text(json.dumps(index, sort_keys=True, indent=1) + "\n")
