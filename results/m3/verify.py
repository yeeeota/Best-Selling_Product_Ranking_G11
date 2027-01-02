"""Run with Python 3.9+ in a directory containing the three CSV files, or pass its path."""
import csv, sys, statistics as s, math
from pathlib import Path

def read(root, name):
    with (root/f'benchmark_{name}.csv').open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))

def analyze(root):
    results, trials, checks = (read(root, f) for f in ['results', 'trials', 'checks'])
    assert len(checks)==33 and len(results)==24 and len(trials)==744
    assert all(t['merge_status']==t['heap_status']=='PASS' for t in checks+results)
    key=lambda t: (int(t['N']), int(t['K_requested']))
    assert len(set(map(key,results)))==24
    assert {(int(c['N']),int(c['K']),int(c['U_positive'])) for c in checks if c['kind']=='REAL'} == {(n,k,int(t['U_positive'])) for t in results for n,k in [key(t)]}
    assert sum(c['kind']=='EDGE' for c in checks)==9
    out=[]; hashes={}
    for t in results:
        n,k=key(t)
        u=int(t['U_positive'])
        assert t['comparable']=='YES' and int(t['K_effective'])==min(k,u)
        rows=sorted((x for x in trials if key(x)==(n,k)),key=lambda x:int(x['trial']))
        assert [int(x['trial']) for x in rows]==list(range(1,32))
        assert all(int(x['U_positive'])==u for x in rows)
        d=dict(N=n,K=k,U=u,all=int(t['U_all']))
        for name in ['hash','merge','heap']:
            x=[float(r[name+'_us']) for r in rows]
            assert all(math.isfinite(v) and v>0 for v in x)
            q1,med,q3=s.quantiles(x,n=4,method='inclusive')
            assert math.isclose(med,float(t[name+'_median_us']),abs_tol=1e-6)
            d[name]=med
            d[name+'_stats']=(min(x),q1,med,q3,max(x),s.stdev(x),(q3-q1)/med*100)
            if name=='hash': assert hashes.setdefault(n,x)==x
        d['ratio']=d['merge']/d['heap']
        assert abs(d['ratio']-float(t['merge_over_heap']))<0.00000051
        d['wins']=sum(float(x['heap_us'])<float(x['merge_us']) for x in rows)
        out.append(d)
    assert sorted(hashes)==[1000,10000,100000,531301]
    for n in hashes: assert sorted(t['K'] for t in out if t['N']==n)==[1,10,50,100,500,next(t['U'] for t in out if t['N']==n)]
    return out

if __name__=='__main__':
    data=analyze(Path(sys.argv[1]) if len(sys.argv)>1 else Path('.'))
    print('PASS: 24 timed cases, 9 edge cases, 744 timing pairs. All medians and speedups verified.')
    print('N, K, Merge median(us), Heap median(us), speedup, Heap wins, IQR/median A(%), B(%)')
    for r in data:
        print(r['N'],r['K'],r['merge'],r['heap'],round(r['ratio'],3),r['wins'],round(r['merge_stats'][-1],2),round(r['heap_stats'][-1],2))
    print('Heap faster in',sum(r['wins'] for r in data),'of 744 timing pairs.')
