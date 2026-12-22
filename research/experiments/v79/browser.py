from http.server import BaseHTTPRequestHandler,HTTPServer
from pathlib import Path
from html import escape
s=Path('versions/compact/v79.cpp').read_text()
i=Path('bin/cf_local/cases/s1217a/p07_s00_N87.in').read_text()
class Page(BaseHTTPRequestHandler):
 def do_GET(self):
  if self.path!='/v79':return self.send_error(404)
  data=''.join(f'<textarea id="{k}" hidden>{escape(v)}</textarea><button onclick="navigator.clipboard.writeText(document.getElementById(\'{k}\').value)">Copy {k} ({len(v)})</button>' for k,v in [('solver',s),('case7',i)]).encode()
  self.send_response(200);self.send_header('Content-Type','text/html');self.end_headers();self.wfile.write(data)
with HTTPServer(('127.0.0.1',18957),Page) as srv:
 srv.timeout=90;srv.handle_request()
