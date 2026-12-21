if not globals().get('useMentor'):exec(open("preferences.py").read())
exec(open("director.py").read().split('\n',2)[2])
rep(' double prob=atof(envs("EXPOSE",".66"));',' double prob=atof(envs("EXPOSE",".66"));')
exec(open('openmake.py').read())
