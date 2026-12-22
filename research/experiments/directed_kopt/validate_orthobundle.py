from validation_first import *
if __name__=='__main__':
 assert any((g/('pathlk'+str(i))).exists()for i in range(87,90))
 if not (g/'donor102264').exists():compile_all('donor102264')
 deployment('lkdeployed_j',63,[64,78,80,83,84,85,86,87,88,89,90,91,92],3490863)
