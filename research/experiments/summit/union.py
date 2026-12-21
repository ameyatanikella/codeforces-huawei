exec((Path(__file__).parent/'arch.py').read_text())
exec((Path(__file__).parent/'fork.py').read_text())
change('atoi(envs("EVERY","128"))','atoi(envs("EVERY","32"))')
change('atof(envs("HEAT","1."))','atof(envs("HEAT","1.3"))')
