#!/usr/bin/env python3
"""
eval_batch_distribution.py — Fase 3 checkpoint-first (ADR 0046)
Lê CSV de tools/run_batch.sh (OBS + ACTIVITY) e produz distribuição de Sentinel
exemplo: urbanização/assentamento em lower-mesopotamia.

Classificação por trajetória (exemplo engenharia, não calibração histórica):
  STRONG  : settlements >=15 e pop>=100k e urban_share>=0.12 no horizonte final
  PARTIAL : settlements >=10 e pop>=80k
  NO_MATCH: resto

Timing (se STRONG/PARTIAL): tick em que settlements>=10 foi atingido pela 1a vez
na série de checkpoints da trajetória.

Uso:
  tools/run_batch.sh packs/lower-mesopotamia-engineering 4000,4001,4002 100,200,300 > /tmp/batch.csv
  python3 tools/eval_batch_distribution.py /tmp/batch.csv
  python3 tools/eval_batch_distribution.py /tmp/batch.csv --sentinel uruk-like --window 200,400
"""
import csv, sys, collections, argparse

def classify(pop, settlements, urban_share_ppm):
    if settlements >= 15 and pop >= 100000 and urban_share_ppm >= 120000:
        return "STRONG"
    if settlements >= 10 and pop >= 80000:
        return "PARTIAL"
    return "NO_MATCH"

def parse_args():
    p = argparse.ArgumentParser()
    p.add_argument("csv", help="batch csv from run_batch.sh")
    p.add_argument("--sentinel", default="urban_formation")
    p.add_argument("--window", default="150,350", help="janela plausível tick início,fim para timing")
    return p.parse_args()

def main():
    args = parse_args()
    window = [int(x) for x in args.window.split(",")]
    w0, w1 = window[0], window[1]
    # OBS rows are grouped by seed: run_batch emits OBS 100,200,300 then ACTIVITY for seed 1, then next seed...
    # We need to reconstitute por seed: assume seeds na ordem de batch; cada bloco tem len(horizons) OBS
    rows = []
    with open(args.csv) as f:
        for line in f:
            line=line.strip()
            if line.startswith("OBS,"):
                # OBS,tick,population,settlements,...
                parts = line.split(",")
                # tick=1, pop=2, settlements=3, urban_share=6
                try:
                    tick=int(parts[1]); pop=int(parts[2]); settlements=int(parts[3]); urban=int(parts[6])
                    rows.append((tick,pop,settlements,urban))
                except: pass
    if not rows:
        print("no OBS rows found", file=sys.stderr); sys.exit(2)
    # Inferir número de seeds: contar quantas vezes tick repete o menor horizon
    # Simplificação: assumir horizons = 100,200,300 se não soubermos; agrupar quando tick diminui
    trajectories = []
    cur=[]
    prev_tick=-1
    for r in rows:
        tick=r[0]
        if cur and tick <= prev_tick:
            trajectories.append(cur); cur=[]
        cur.append(r); prev_tick=tick
    if cur: trajectories.append(cur)
    N=len(trajectories)
    counter=collections.Counter()
    taus=[]
    timing_counter=collections.Counter()
    for traj in trajectories:
        # classificação pelo último checkpoint
        last=traj[-1]
        c=classify(last[1], last[2], last[3])
        counter[c]+=1
        if c in ("STRONG","PARTIAL"):
            # primeiro tick com settlements>=10
            t_first=None
            for tick,pop,sett,urb in traj:
                if sett>=10:
                    t_first=tick; break
            if t_first is not None:
                taus.append(t_first)
                if w0 <= t_first <= w1:
                    timing_counter["PLAUSIBLE"]+=1
                elif t_first < w0:
                    timing_counter["TOO_EARLY"]+=1
                else:
                    timing_counter["TOO_LATE"]+=1
            else:
                timing_counter["TOO_LATE"]+=1
        else:
            # NO_MATCH não entra em timing, mas contar como fora
            pass
    print(f"# Sentinel: {args.sentinel} N={N} window={w0}..{w1}")
    for k in ["STRONG","PARTIAL","NO_MATCH"]:
        v=counter[k]; p=v/N if N else 0
        print(f"{k}={v} ({p:.1%})")
    if taus:
        taus_sorted=sorted(taus)
        median=taus_sorted[len(taus_sorted)//2]
        mean=sum(taus)/len(taus)
        print(f"tau_first_settlement>=10: mean={mean:.1f} median={median} min={min(taus)} max={max(taus)} n={len(taus)}")
        for k in ["PLAUSIBLE","TOO_EARLY","TOO_LATE"]:
            v=timing_counter[k]; p=v/len(taus) if taus else 0
            print(f"timing {k}={v} ({p:.1%})")
    else:
        print("no tau (nenhuma trajetória atingiu threshold)")

if __name__=="__main__": main()
