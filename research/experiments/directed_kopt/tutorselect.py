from tutorrelease import *
def options():
 return {'pathlk20':tutor(2),'pathlk21':tutor(22),'pathlk22':tutor(2,True)}
if __name__=='__main__':
 x=options();publish(x,goal=66290);confirm(x)
