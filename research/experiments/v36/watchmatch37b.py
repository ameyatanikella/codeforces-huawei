exec(open("match37b.py").read())
assert hashlib.sha256(s.encode()).hexdigest()==__import__("json").loads(Path("../v37/records/match37b.json").read_text())["readable_sha256"]
exec(open("observe37.py").read())
