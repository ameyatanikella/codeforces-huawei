exec(open("openings_mentor.py").read())
add(' void mentor(const State&s,RNG&rng){',inc("radius"))
rep('w.mentor(st,rng);return 0;', 'w.radius(st);return 0;')
