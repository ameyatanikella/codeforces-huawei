exec(open('relatedc.py').read())
s=s[:s.index('int main(){')]+'#include <cassert>\n'+inc('check_related')
