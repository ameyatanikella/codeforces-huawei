## Historical source check during the second calibration batch

The project control and the archived v20 submission differ. The [v20 result record](../research_v20/README.md) associates the 909.648971 result with solver_v20_submit.cpp, which uses 4.55 CPU seconds. Its official run averaged 4.532 seconds with a range of 4.500 to 4.578. The project control has a 4.75 second default, changes beyond the timer and an observed simulated CPU mean of 4.7445 on the first development set at typical load. Both project copies are identical. Neither has been edited.

| Used as | File | SHA-256 |
|---|---|---|
| v20 running control | versions/compact/v20.cpp | dd0817e911cbde11a5d22b4128b6409b4ebb57b1c42edb8cc129f20ae88495fa |
| v20cf historical submission | research/sources/unreleased/solver_v20_submit.cpp | af8889747219fcb7af0f5c7c0c4b2e6a552d979fcaccf4e8fd6fd1aa17acb2ca |

This correction was declared during mix02, before choosing any surviving family, before running the archived code or reserving any results as validation observations. Keep the first proposal set fixed, including the old project-control prior. Add the archived binary to all following fitting and scoring panels. For the first 600 instances run a supplementary matched panel with the archived build, project control and v27b. Keep the same bytes, simulated share, scheduler seed, default solver seed, compiler and calibration scheme. Time-dependent local rates and the new launch order will vary. Record the difference between repeated project controls separately.

history_views.py stores score tables only under bin/cf_local/historical. Each combines the original predeclared comparisons with the archived v20cf column labeled v20 to match the official CSV. It checks case, compiler, load, solver seed, archived source identity and input hashes before projecting. Only the raw runs under bin/cf_local/runs contain complete timing evidence. Verify raw runs, including the two supplemental sets and both controls. Keep the original fitting, assignment and selection functions unaltered and use patch_history.py to reproduce the changed command sequence. The alternative selection script is alternative_matched.sh. The original 25-profile audits use both controls, with historical level diagnostics referring to v20cf. Neither v20 build is a release candidate.
