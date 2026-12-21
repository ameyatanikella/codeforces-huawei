exec((Path(__file__).parent/'arch.py').read_text())
change('static int archEvery=atoi(envs("EVERY","128")),archLen=atoi(envs("SIZE","5"));','static constexpr int archEvery=32,archLen=5;')
change('static double archStart=atof(envs("START",".29")),archHeat=atof(envs("HEAT","1."));','static constexpr double archStart=.29,archHeat=1.3;')
