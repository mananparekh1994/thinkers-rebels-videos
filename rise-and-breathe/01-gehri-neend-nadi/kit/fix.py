from snd import *
from snd import _k
import unicodedata as U
N=lambda s:U.normalize('NFC',s)
F={'बहते':'bˈɛhteː','कहीं':'kəhˈĩː','हिलकर':'hˈɪlkəɾ','झुककर':'ɟʰˈʊkkəɾ','रहने':'ɾˈɛhneː','समय':'səmˈɛː','नींद':'nˈĩːnd','साँस':'sˈãːs','शांत':'ʃˈaːnt','चेहरा':'cˈɛhɾaː','गहरे':'ɡˈɛhɾeː','बह':'bˈɛh','सुबह':'sˈʊbɛh','जगह':'ɟˈʌɡɛh','छह':'cʰˈɛː','बढ़':'bˈʌɽʰ','महसूस':'mɛhsˈuːs','दोहराना':'dˌoːhɾˈaːnaː','कहूँगा':'kəhˈũːɡaː','गिनूँगा':'ɡɪnˈũːɡaː','चाँद':'cˈãːnd','दाँतों':'dˈãːtõː','पाँच':'pˈãːc','जाँघें':'ɟˈãːɡʰẽː','आँखें':'ˈãːkʰẽː','फ़िक्र':'fˈɪkɾ','उंगलियों':'ˈʊŋɡlɪjõː','उंगलियाँ':'ˈʊŋɡlɪjãː','हूँ':'hˈũː','पहुँचना':'pəhˈũːcnaː','चिंता':'cˈɪntaː','पिंडलियाँ':'pˈɪɳɖlɪjˌãː','कल्पना':'kˈʌlpnaː','हवा':'həʋˈaː','बदलना':'bədˈʌlnaː','रात्रि':'ɾˈaːtɾiː','लकीर':'ləkˈiːɾ','इन्हें':'ˈɪnhẽː'}
FN={U.normalize('NFC',k):v for k,v in F.items()}
def snd(t):
    a=[x for x in t.replace('।',' .').split()];b=sounds(t).split()
    a=[x for x in a if x!='.'];out=[]
    for x,y in zip(a,b):
        y=N(y);core=y.strip(',.');tail=y[len(core):] if y.startswith(core) else ''
        w=N(x.strip(',.'));core=N(FN.get(w,core))
        core=re.sub('([ãõĩũẽ])(?!ː)',r'\1ː',core)
        if w.endswith('ी') and core.endswith('i'):core+='ː'
        out.append(core+tail)
    return U.normalize('NFD',' '.join(out))
if __name__=='__main__':
    V=_k.tokenizer.vocab;bad=set()
    for s,t,p in L:
        q=snd(t);bad|={c for c in q if c not in V}
    print('not in voice alphabet:',bad)
    for i in(4,8,15,30,52,62):print(L[i][1],'|',snd(L[i][1]))
