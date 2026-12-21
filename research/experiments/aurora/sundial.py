# Keep the Windows CPU target. A reliable process clock excludes
# descheduling. Use the older 5.8 s secondary watchdog on Windows only,
# keep explicit ROUTE_TL in strict wall-clock mode and fall back to
# wall time on a failed reading. Interpolated timestamps are monotone.
change(' double cpu=lastCPU+(wall-lastWall);\n return max(cpu,wall*(4.75/4.82));',''' // Interpolation can run ahead of a coarse process time sample.
 // Preserve monotonicity without charging the search for preemption.
 static double used=0.;
 used=max(used,lastCPU+(wall-lastWall));
 return max(used,wall*(4.75/5.8));''')
