# writes captions.vtt from lines.txt and cues.txt, and prints the times for the page's "Watch this part" links
import re
C=[tuple(map(float,l.split())) for l in open('cues.txt')];L=[l.rstrip('\n').split('|')[1] for l in open('lines.txt')]
f=lambda t:'%02d:%02d:%06.3f'%(t//3600,t%3600//60,t%60)
o=['WEBVTT','']
for (a,b),x in zip(C,L):
  p=re.findall(r'[^.]+\.',x);n=sum(map(len,p));t=a
  for q in p:
    e=t+(b-a)*len(q)/n;o+=[f'{f(t)} --> {f(e)} line:4%',q.strip(),''];t=e
open('captions.vtt','w').write('\n'.join(o))
print([round(x,1) for x in(C[1][0]-1,C[3][0]-.5,C[10][0]-.4,C[12][0]-.4,C[14][0]-.3,C[17][0]-.8,C[22][0]-.4,C[23][0]-.4)])
