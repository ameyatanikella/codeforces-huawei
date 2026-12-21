s=sub(s,'struct Film{','struct Film{\n'+(D/'replay.inc').read_text())
s=sub(s,'  steps=it;', '  filmstrip(s,w,f);steps=it;')
s=sub(s,'    double a=BEST_F;','    film.base=cur;double a=BEST_F;')
s=sub(s,'film.print();','film.print();film.replay();')
