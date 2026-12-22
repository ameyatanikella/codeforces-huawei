import subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Patch main right after makeCandidates() to load a reference .out file from env REF_OUT and check how many of its edges are in preferred[u] and invQ[v]!
hook = """
 makeCandidates();
 if (const char* rf = getenv("REF_OUT")) {
  ifstream fin(rf);
  vector<int> p(N);
  for (int i = 0; i < N; i++) { fin >> p[i]; p[i]--; }
  int inPref = 0, inTop6 = 0, inTop13 = 0, inInvQ = 0;
  State tmp; tmp.init(p);
  edgePrices(1.0 / max(1.0, Qsum + tmp.G));
  prepareIncoming();
  double missS = 0, hitS = 0;
  for (int i = 0; i + 1 < N; i++) {
   int u = p[i], v = p[i+1];
   int rk = -1;
   for (int k = 0; k < (int)preferred[u].size(); k++) if (preferred[u][k] == v) { rk = k; break; }
   if (rk >= 0) { inPref++; hitS += sv(u, v); if (rk < 6) inTop6++; if (rk < 13) inTop13++; }
   else missS += sv(u, v);
   bool iq = false;
   for (int k = 0; k < nr[v]; k++) if (invQ[v][k] == u) { iq = true; break; }
   if (iq) inInvQ++;
  }
  int m = N - 1 - inPref;
  printf("inTop6=%3d/%d (%4.1f%%) inTop13=%3d (%4.1f%%) inPref24=%3d (%4.1f%%) MISS=%3d (meanS=%.1f vs hit=%.1f) inInvQ12=%3d (%4.1f%%)\\n",
         inTop6, N-1, 100.0*inTop6/(N-1), inTop13, 100.0*inTop13/(N-1), inPref, 100.0*inPref/(N-1),
         m, m ? missS/m : 0.0, inPref ? hitS/inPref : 0.0, inInvQ, 100.0*inInvQ/(N-1));
  return 0;
 }
"""
assert " makeCandidates();" in src
src = src.replace(" makeCandidates();", hook, 1)
open("research/experiments/v39_fresh/check_pref.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-std=c++23", "research/experiments/v39_fresh/check_pref.cpp", "-o", "research/experiments/v39_fresh/check_pref"])
