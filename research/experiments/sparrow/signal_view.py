"""Read-only, short-lived local preview of the generated signals report."""
from http.server import HTTPServer,BaseHTTPRequestHandler
import time
from pathlib import Path
content=(Path(__file__).parent/'signals.html').read_bytes()
class View(BaseHTTPRequestHandler):
 def do_GET(self):
  if self.path!='/signals.html' or self.headers.get('Host')!=host:
   self.send_error(404);return
  self.send_response(200)
  self.send_header('Content-Type','text/html; charset=utf-8')
  self.send_header('Content-Length',str(len(content)))
  self.send_header('Cache-Control','no-store')
  self.send_header('Content-Security-Policy',"default-src 'none'; style-src 'unsafe-inline'; script-src 'unsafe-inline'; base-uri 'none'; frame-ancestors 'none'")
  self.end_headers();self.wfile.write(content)
  self.server.done=True
with HTTPServer(('127.0.0.1',0),View)as server:
 host='127.0.0.1:'+str(server.server_port)
 print('http://'+host+'/signals.html',flush=True)
 server.timeout=2;server.done=False;until=time.monotonic()+180
 while not server.done and time.monotonic()<until:server.handle_request()
