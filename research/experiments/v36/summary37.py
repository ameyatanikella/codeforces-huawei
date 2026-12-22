"""Paired release comparisons only. No calibration offsets."""
import csv,collections,json
from pathlib import Path
from matched37 import ROOT,OUT,RESEARCH,record,sha,read_panel
from pairedc import measure
R=RESEARCH/'results/v37';R.mkdir(exist_ok=True)
D=Path('../v37')
def tables(release,plans):
    rows=[];behavior=[]
    for title,tags,arm in plans:
        panel=[(t,*read_panel(t))for t in tags]
        for t,s,r in panel:
            prog={a['name']:a['source_sha']for a in s['arms']}
            assert prog[arm]==release['sha256']
            assert prog['v36d']==release['parent_sha256']
            for name in prog:
                selected=[q for q in r if q['arm']==name]
                assert len(selected)==len(s['sources'])
                behavior.append(dict(series=title,tag=t,arm=name,mode=s['mode'],cases=len(selected),
                          errors=sum(q['status']!='OK'for q in selected),max_wall=max(float(q['time'])for q in selected),
                          max_cpu=max(float(q['cpu'])for q in selected),
                          max_mib=max(float(q['rss'])for q in selected),source=prog[name]))
        for control in ['v36d','v36c','v27b','v20','v36','v36b']:
            if control not in prog:continue
            s,_=measure(panel,arm,control)
            low,high=s['profile_bootstrap95']
            rows.append(dict(series=title,vs=control,n=s['n'],**s['per25'],low=low,high=high,
                       WLT='/'.join(map(str,s['WLT'])),wins=s['panels_up'],panels=len(s['panel_deltas']),
                       fails=s['status_failures'],ref_fails=s['control_failures']))
    for table,items in [('comparisons',rows),('resources',behavior)]:
        with (R/(table+'.csv')).open('w',newline='')as f:
            w=csv.DictWriter(f,fieldnames=list(items[0]));w.writeheader();w.writerows(items)
    return rows,behavior
def panels():
    chosen=[('First screen',['start37'],'match37')]
    if record('confirm37').exists():
        spec=json.loads(record('confirm37').read_text())
        for label,items in [('Fresh',spec['panels']),('55% CPU',[spec['stress']]),('Default time',[spec['shh']])]:
            tags=[i['tag'] for i in items]
            done=[t for t in tags if (OUT/'runs'/t/'checksums.json').is_file()]
            if len(done)==len(tags):chosen.append((label,done,'v37'))
            elif done:chosen.append((label+' (interim)',done,'v37'))
    return chosen
def main():
    meta=json.loads((D/'v37.lock.json').read_text())
    assert sha(D/'release/v37.cpp')==meta['sha256'] and sha(RESEARCH/'sources/former_names/solver_v37.cpp')==meta['published_source']
    rows,usage=tables(meta,panels())
    print('sample baseline n pt delta lo hi W/L/T')
    for row in rows:print(row['series'],row['vs'],row['n'],*[round(row[k],4)for k in ('points','delta','low','high')],row['WLT'])
    write_report(meta,rows,usage)
def write_report(meta,rows,usage):
    judge=R/'judge_summary.csv'
    reports={}
    if judge.exists():
        for row in csv.DictReader(judge.open()):
            if row['baseline'].startswith('v36d_g'):reports[row['run']]=(float(row['points']),float(row['delta']),row['wins']+'/'+row['losses']+'/'+row['ties'])
    text=['# v37 test release','',
        'The [submission](../../versions/compact/v37.cpp) starts from [v36d](../sources/former_names/solver_v36d.cpp). See the [readable v37 source](../sources/former_names/solver_v37.cpp), [diff](../experiments/v37/v37_vs_v36d.diff), [experiment plan](../experiments/v37/plan.md) and [source record](../experiments/v37/v37.lock.json).','',
        f'It occupies {meta["bytes"]:,} bytes, or {meta["crlf"]:,} including Windows line endings. Its frozen SHA-256 is `{meta["sha256"]}`.','',
        '## Judge comparison against v36d','']
    if not reports:
        text+=['The target is 915. The best reported v36d run was 912.7236441376 with G++20. No v37 judge score has been recorded.']
    else:
        text+=['| Compiler | v36d | v37 | Change | W/L/T | Gap to 915 |','|---|---:|---:|---:|---:|---:|']+[f'| G++{k[-2:]} | {v-d:.10f} | {v:.10f} | {d:+.5f} | {wlt} | {915-v:.5f} |'for k,(v,d,wlt) in sorted(reports.items())]
    if len(reports)==2:
        text+=['','Both builds passed all 25 cases. Peak time was 4,687 ms in C++23 and 4,656 ms in C++20, and both peaked at 46 MB. Averaging the two reports within each case gives 912.48003. The change from v36d averaged +0.08224, with a 95% interval from −0.21749 to +0.38019. The average change from v27b was +0.75239, with a 95% interval from +0.15853 to +1.29826. The intervals describe variation across paired cases in these two submissions.','',
               'Averaging compilers, v37 gained 0.13455 over v36d on cases 4, 6 and 10 together and lost 0.05231 elsewhere. Cases 10 and 23 account for 0.59687 of the 0.92069 difference in the v37 versus v36d change between compilers. These are descriptive comparisons. No source conditional depends on those cases. See [judge measurements](v37/judge_summary.csv), [differences by input](v37/judge_by_case.csv) and [estimated changes](v37/judge_averages.csv).']
    text+=['','## Search','',
      'The fixed-separator move from v36d is still available. One in eight scheduled calls can first select a directed link and find the best position between its endpoints to join them. For each separator, the two adjacent block rotations can independently keep a side fixed or move up to five agents. Each endpoint can travel more than twelve positions. A separate improvement to the candidate lists estimates what both endpoints would cost if they shared all predecessors. The ranking uses a 0.4 weight on the extra charge. Only the actual score can improve the saved legal order. The wall-clock guard now targets 4.80 seconds at reduced CPU share.','',
      '## Local comparisons','',
      'Results below use the supplied scorer. Each row compares the same inputs and normalizes to 25 cases. The interval resamples families. All failures count as zero. These totals differ from the Codeforces target because input distributions and timing differ. The first screen was exploratory. The four fresh batches, stress condition and unscaled comparison were [registered](../experiments/v36/cfstat/confirmations/confirm37.json) separately.','',
      '| Set | Ref | Cases | v37 | Ref score | Difference | 95% interval | W/L/T | Sets ahead |',
      '|---|---|---:|---:|---:|---:|---:|---:|---:|']
    primary=[r for r in rows if r['vs']=='v36d']
    for r in sorted(primary,key=lambda row:0 if row['series'].startswith('Fresh')else 1):
        text.append('| {series} | {vs} | {n} | {points:.4f} | {control:.4f} | {delta:+.4f} | {low:+.4f} to {high:+.4f} | {WLT} | {wins}/{panels} |'.format(**r))
    text+=['','The main reference is the exact v36d submission in every row. Secondary references are in the CSV. The first screen and the four independent batches are separate. The stress check repeats the first fresh batch at 55% simulated CPU share.']
    for r in primary:
        if r['series'].startswith('Fresh'):
            text+=['','On {n} fresh inputs v37 changed the score by {delta:+.4f} per 25 versus v36d. Link quality contributed {gain:+.4f}, token cost {cost:+.4f}, risk {risk:+.4f} and failures {failure:+.4f}.'.format(**r)]
        if r['series']=='Default time' and r['fails']:
            t='confirm37shh'
            plan,jobs=read_panel(t)
            bad=[q for q in jobs if q['arm']=='v37' and q['status']!='OK']
            for q in bad:
                ref=next(j for j in jobs if j['file']==q['file'] and j['arm']=='v36d')
                text+=['',f"The default-time v37 run on {q['file']} received {q['status']} with {float(q['time']):.4f} s elapsed and {float(q['cpu']):.4f} s CPU. It scored zero against v36d’s {float(ref['points']):.5f}. The remaining inputs contributed {r['delta']-r['failure']:+.5f} together. The timing data alone cannot establish the cause."]
                if (OUT/'runs/repeat37cold/checksums.json').exists():
                    retry,again=read_panel('repeat37cold')
                    j=next(b for b in again if b['arm']=='v37' and b['input_sha']==q['input_sha'])
                    assert all(next(b['source_sha'] for b in p['arms'] if b['name']=='v37')==meta['sha256'] for p in (plan,retry))
                    text+=['',f"A separate repeat of the same input and source returned {j['status']} with {float(j['time']):.4f} s elapsed and {float(j['cpu']):.4f} s CPU. The comparison table retains the original zero."]
    text+=['','The first screen gained 0.3746 points from lower token bills against v36d. Link quality cost 0.3765 and risk cost 0.2255. See [paired components](v37/comparisons.csv) for all panels.','',
      '## Checks','',
      '- The [exhaustive search test](../experiments/v37/match37_proof.log) covered 5,880 pair searches, 366,264 complete orders and 15,152 ranked lists. The optimal meeting in 302 searches improved on every choice within the old distance limit. The same checks passed with address and undefined behavior sanitizers.',
      '- Three local builds returned identical orders and the enumerated optimum on all 120 small inputs. Both Linux GNU builds passed both public examples, with the release controls checked on the same inputs. These checks cover GCC 13.2 in C++20 mode and GCC 14.2 in C++23 mode. See [GNU results](../experiments/cf_local/submit37.log).',
      '- An unmodified run on a 497-agent input took 4.68 seconds and reached 35.55 MiB maximum resident memory using macOS time -l. The compact line break between a member-access dot and a method call produces a Clang indentation warning. The reference outputs match the readable build. See [audit log](../experiments/v37/match37_release.log) and [memory check](../experiments/v37/match37_peak.log).','',
      '| Set | Mode | Outputs | Failed | Max wall, s | Max RSS, MiB |',
      '|---|---|---:|---:|---:|---:|']
    for title,tags,arm in panels():
        u=[e for e in usage if e['arm']==arm and e['series']==title]
        text+=['| %s | %s | %s | %s | %.4f | %.2f |'%(title,u[0]['mode'],sum(o['cases']for o in u),sum(o['errors']for o in u),max(o['max_wall']for o in u),max(o['max_mib']for o in u))]
    text+=['','Simulator wall times are local elapsed times. The rate calibration models judge speed within the search. The release mode runs the exact source and leaves both time and seed overrides unset. See [resource log](v37/resources.csv).']
    (R.parent/'v37_analysis.md').write_text('\n'.join(text)+'\n')
if __name__=='__main__':main()
