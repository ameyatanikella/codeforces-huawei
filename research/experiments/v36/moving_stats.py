from factorc import analyze

analyze(
    "motion02",
    {
        "simple": [("g10", "aimone"), ("g11", "g01")],
        "fan": [("g01", "aimone"), ("g11", "g10")],
        "side": [("g11", "gtrial"), ("aimone", "counter")],
        "length": [("g11", "aimone"), ("gtrial", "counter")],
        "both_vs_control": [("g11", "counter")],
        "unit": [("g11", "gcheap")],
        "time": [("g11", "gnext")],
        "far": [("g11", "gfar")],
        "frequency": [("ghigh", "glow")],
        "combined": [("steersmall", "aimslotb")],
    },
)
