exec((d/'exchange.py').read_text())
sub('double(dx*(s.PP[N]-s.PP[h])+dy*s.PO[l])','double(dx*(s.PP[b]-s.PP[h])+dy*(s.PO[l]-s.PO[a]))')
