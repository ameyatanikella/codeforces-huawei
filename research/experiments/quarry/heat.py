s=sub(s,'struct Film{','struct Film{\n'+(D/'heat.inc').read_text())
s=sub(s,'  steps=it;','  steps=it;track(s,f);')
s=sub(s,'   // The widening gate','   coin*=film.heat[m.b];\n   // The widening gate')
