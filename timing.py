# works out when each line is spoken, from lines.txt (the first number is the pause after the line) and dur.json
import sys,json,os
L=[l.rstrip('\n').split('|') for l in open('lines.txt')];D=json.load(open('dur.json')) if os.path.exists('dur.json') else [len(b.split())/2.7+.2 for a,b in L]
t=6.4;o=[]
for (g,b),d in zip(L,D):o.append((t,t+d));t+=d+float(g)
open('cues.txt','w').write('\n'.join('%.3f %.3f'%c for c in o));open('end.txt','w').write('%.3f'%(t+3.2));print('film length %.1f s'%(t+3.2))
