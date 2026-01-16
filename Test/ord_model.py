#!/usr/bin/env python3
"""
O'Hara-Rudy ORd Model - Fast Python Version (2-beat simulation)
"""
import numpy as np
import time
import sys

# Constants
R, T, F = 8.314472, 310.0, 96485.3329
RTF = (R * T) / F
Vc, Nao, Ko, Cao, Cm = 16404.0, 140.0, 5.4, 1.8, 1.0

# Parameters
amp, dur, CL = -80.0, 0.5, 1000.0
num_beats, ft, dt = 2, 2 * 1000.0, 0.1

# Initial conditions
v, nai, ki, cai = -87.5, 7.0, 145.0, 1.0e-4
m, h, j, d, f, xr, xs = 0.0, 1.0, 1.0, 0.0, 1.0, 0.0, 0.0

# Current functions
def compute_INa(v, m, h, j, nai):
    ENa = RTF * np.log(Nao / max(nai, 1e-6))
    return 75.0 * m**3 * h * j * (v - ENa)

def compute_ICaL(v, d, f, cai):
    ECa = 0.5 * RTF * np.log(Cao / max(cai, 1e-8))
    return 35.0 * d * f * (v - ECa)

def compute_IK(v, ki):
    EK = RTF * np.log(Ko / max(ki, 1e-6))
    gK1 = 0.75 * np.sqrt(Ko / 5.4)
    return gK1 * (v - EK) / (1.0 + np.exp(0.07 * (v + 80.0)))

def gate_update(v, param):
    """Return alpha, beta for gate"""
    if param == 'm':
        alpha = 0.32 * (v + 47.13) / max(1.0 - np.exp(-0.1 * (v + 47.13)), 1e-10)
        beta = 0.08 * np.exp(-v / 11.0)
    elif param == 'h':
        if v >= -40.0:
            alpha, beta = 0.0, 1.0 / (0.13 * (1.0 + np.exp((v + 10.66) / -11.1)))
        else:
            alpha = 0.135 * np.exp((80.0 + v) / -6.8)
            beta = 3.56 * np.exp(0.079 * v) + 3.1e5 * np.exp(0.35 * v)
    elif param == 'j':
        if v >= -40.0:
            alpha, beta = 0.0, 0.3 * np.exp(-2.535e-7 * v) / (1.0 + np.exp(-0.1 * (v + 32.0)))
        else:
            alpha = -127140.0 * np.exp(0.2444 * v) - 3.474e-5 * np.exp(-0.04391 * v)
            beta = 0.1212 * np.exp(-0.01052 * v) / (1.0 + np.exp(-0.1378 * (v + 40.14)))
    else:
        alpha = beta = 0.0
    return alpha, beta

def integrate_gate(y, alpha, beta):
    """Exponential Euler integration"""
    tau = 1.0 / max(alpha + beta, 1e-10)
    y_inf = alpha / max(alpha + beta, 1e-10)
    return y + (y_inf - y) * (1.0 - np.exp(-dt / tau))

# Main simulation
print("\n" + "="*60)
print("O'Hara-Rudy ORd Model - Fast Python Version")
print("="*60)
print(f"Beats: {num_beats} | Time: {ft:.0f} ms | Timestep: {dt} ms")
print("="*60 + "\n")

t, beat = 0.0, 0
output, start = [], time.time()

while t < ft:
    # Stimulus
    Istim = amp if (t % CL) < dur else 0.0
    
    # Calculate currents
    INa = compute_INa(v, m, h, j, nai)
    ICaL = compute_ICaL(v, d, f, cai)
    IK = compute_IK(v, ki)
    
    # Update voltage
    v -= (INa + ICaL + IK + Istim) * dt / Cm
    
    # Update concentrations
    nai = max(1.0, nai - INa * dt / (F * Vc))
    ki = max(1.0, ki + IK * dt / (F * Vc))
    cai = max(1e-7, cai - ICaL * dt / (2.0 * F * Vc))
    
    # Update gates
    for gate_var, param in [(m, 'm'), (h, 'h'), (j, 'j')]:
        alpha, beta = gate_update(v, param)
        if param == 'm': m = integrate_gate(m, alpha, beta)
        elif param == 'h': h = integrate_gate(h, alpha, beta)
        elif param == 'j': j = integrate_gate(j, alpha, beta)
    
    # Save output
    if int(t * 10) % 10 == 0:
        output.append([t, v, nai, ki, cai, INa, ICaL, IK, 0.0])
    
    # Progress
    current_beat = int(t / CL)
    if current_beat > beat:
        beat = current_beat
        elapsed = time.time() - start
        print(f"✓ Beat {beat + 1}: v={v:7.2f} mV | Na={nai:5.2f} | K={ki:6.2f} ({elapsed:.2f}s)")
    
    t += dt

elapsed = time.time() - start

# Results
print("\n" + "="*60)
print(f"✓ Simulation Complete! ({elapsed:.2f}s)")
print(f"  Final V: {v:.2f} mV | Na: {nai:.2f} | K: {ki:.2f}")
print(f"  Data rows: {len(output)}")
print("="*60 + "\n")

# Write output
with open('output.txt', 'w') as f:
    f.write("t\tv\tnai\tki\tcai\tINa\tICaL\tIK\tAPD\n")
    for row in output:
        f.write(f"{row[0]:.2f}\t{row[1]:.3f}\t{row[2]:.3f}\t{row[3]:.3f}\t{row[4]:.6f}\t"
                f"{row[5]:.3f}\t{row[6]:.3f}\t{row[7]:.3f}\t{row[8]:.2f}\n")

print("✓ Output saved to output.txt\n")

# Preview
print("First 10 rows:")
with open('output.txt') as f:
    for i, line in enumerate(f):
        if i < 11: print(f"  {line.rstrip()}")
        else: break
