## Run actual GNU compilers on the Mac

When Docker Desktop is running, use the two locally cached x86-64 images together. They contain Linux GCC 13.2.0 for C++20 and 14.2.0 for C++23. This is the closest compiler check here. The judge OS and load can still differ. The compiler names, flags and probe rates are recorded for each attempt. The pinned Linux images are only needed for this command.

```sh
python3 research/tools/cf_gnu.py v36 v36b --tag dual01 --siblings 1
python3 research/tools/cf_gnu.py --tag dual01 --report
```

An optional `--std 20` or `--std 23` runs one compiler. Use `--mode release` for actual default limits and `--workers 1` for the most conservative local timing. Add a new candidate name or a project-relative .cpp path to compare it with the same controls. Use `--inputs <file-or-directory>` in place of generating new cases. `--report` works from saved evidence without Docker. Output goes to `bin/cf_local/gnu20/runs/<tag>`, `bin/cf_local/gnu23/runs/<tag>` and `bin/cf_local/reports/<tag>/`.

On a different machine with Docker Desktop, `python3 research/tools/cf_gnu.py --pull` fetches the two pinned official GCC images. The compiler runs use networking disabled, a read-only staged source directory and separate build and results directories. Source code and inputs are never sent to Codeforces or to an external runner. Cross-compilation times on Apple silicon include translation overhead. The simulator measures the translated workloads independently.

