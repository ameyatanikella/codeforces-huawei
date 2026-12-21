# Serve only verified C++ candidates on the loopback interface for the contest
# form. The preview exits as soon as the named pages have each been read.
import sys,time
from pathlib import Path
from http.server import HTTPServer,BaseHTTPRequestHandler
names={'meter','meter2','meter3','meter4','beamMeter'}
published={}
for name in sys.argv[1:]:
 assert name in names
 a=Path('bin/sparrow',name+'_min.cpp').read_bytes()
 assert len(a)+a.count(b'\n')<=65536 and b'meter p%' in a
 published['/'+name+'.txt']=a
assert published
class SourcePreview(BaseHTTPRequestHandler):
 def do_GET(self):
  item=published.get(self.path)
  if item is None or self.headers.get('Host')!=base or self.headers.get('Sec-Fetch-Dest','document')!='document':
   self.send_error(404);return
  self.send_response(200)
  self.send_header('Content-Type','text/plain; charset=utf-8')
  self.send_header('Content-Length',str(len(item)))
  self.send_header('Cache-Control','no-store')
  self.send_header('X-Content-Type-Options','nosniff')
  self.send_header('Content-Security-Policy',"default-src 'none'; frame-ancestors 'none'")
  self.end_headers()
  self.wfile.write(item)
  published.pop(self.path,None)
with HTTPServer(('127.0.0.1',0),SourcePreview)as server:
 base='127.0.0.1:'+str(server.server_port)
 for path in published:print('http://'+base+path,flush=True)
 until=time.monotonic()+300
 server.timeout=2
 while published and time.monotonic()<until:server.handle_request()
