"""Keep the current submission reference explicit without rewriting saved panels."""
from pathlib import Path

PRIMARY = "v36d"
LEGACY = "v27b"


def with_reference(versions, baseline=None):
    """Add v36d once by default. Respect explicit comparisons and file paths."""
    selected = list(versions)
    names = {Path(v).stem if str(v).endswith(".cpp") else str(v) for v in selected}
    desired = baseline or PRIMARY
    if desired == PRIMARY and PRIMARY not in names:
        selected.insert(0, PRIMARY)
        names.add(PRIMARY)
    if desired not in names | {"v20", LEGACY}:
        raise ValueError(f"Include the requested reference {desired} among the candidates")
    return selected, desired


def common_reference(groups, baseline=None):
    """Match every candidate to the same observed build across all saved runs."""
    common = set.intersection(*(set(group) for group in groups))
    if baseline is not None:
        if baseline not in common:
            raise ValueError(f"{baseline} is absent from at least one panel")
        return baseline
    for name in (PRIMARY, LEGACY, "v20"):
        if name in common:
            return name
    raise ValueError("Supply --baseline with a build common to the panels")
