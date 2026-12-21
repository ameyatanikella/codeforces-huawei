exec(open("meet37.py").read())
assert hashlib.sha256(s.encode()).hexdigest()==__import__("json").loads(Path("../v37/records/meet37.json").read_text())["readable_sha256"]
exec(open("observe37.py").read())
