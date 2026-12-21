"""Keep predeclared fitting and decision formulas with the corrected historical v20 data."""

from pathlib import Path

for src, dest in [
    ("eval_second_original", "eval_second"),
    ("eval_third_original", "eval_third"),
    ("audit_original", "audit"),
    ("alternative", "alternative_matched"),
]:
    s = Path(src + ".sh").read_text()
    s = s.replace("source allow_failed.sh", "source allow_failed.sh\nsource historical.sh")
    s = s.replace("local_panel v", "local_panel v20cf v")
    s = s.replace("python3 fit.py", "history_fit fit.py").replace(
        "python3 assign.py", "history_fit assign.py"
    )
    s = s.replace("python3 assessment.py", "history_fit assessment.py").replace(
        "python3 readout.py", "history_fit readout.py"
    )
    if dest == "eval_second":
        s = s.replace(
            "history_fit fit.py families_second",
            "bash interleave.sh\nbash exact_replay.sh\nhistory_fit fit.py families_second",
        )
        s = s.replace(
            "history_fit fit.py families_finalist",
            "view mix03 repeat03\nhistory_fit fit.py families_finalist",
        )
    if dest == "eval_third":
        s = s.replace("history_fit fit.py families_lock", "view tune04\nhistory_fit fit.py families_lock")
    if dest == "audit":
        s = s.replace(
            "history_fit assessment.py",
            "view auditlegacy1 auditlegacy2 auditoldlaw1 auditoldlaw2 auditupdated1 auditupdated2\nhistory_fit assessment.py",
        )
    if dest == "alternative_matched":
        s = s.replace(
            "history_fit fit.py families_prior", "view refine\n   history_fit fit.py families_prior"
        )
        s = s.replace(
            "python3 decision.py", "view reviewlock reviewprior reviewlegacy\n   history_fit decision.py"
        )
        s = s.replace(
            "history_fit assessment.py", "view auditprior1 auditprior2\n   history_fit assessment.py"
        )
    Path(dest + ".sh").write_text(s)
