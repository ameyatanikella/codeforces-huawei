exec(open('current.py').read())
exec('def fuse()'+open("coreflow.py").read().split("def fuse()",1)[1])
fuse()
