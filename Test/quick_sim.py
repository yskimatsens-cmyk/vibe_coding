import numpy as np
import time

print("⚡ Simulation started...")
start = time.time()

# Ultra-fast parameters
v, nai, ki = -87.5, 7.0, 145.0
dt = 1.0  # Large timestep
t_max = 2000  # 2 beats only

output = []

for t in np.arange(0, t_max, dt):
    # Simple voltage dynamics
    if t % 1000 < 0.5:
        stim = -80.0
    else:
        stim = 0.0
    
    # Very simple model
    if -90 < v < -30:
        dv = (stim - 5.0 * (v + 80.0)) * dt / 1.0
        v += dv
        nai += dt * 0.01
        ki -= dt * 0.005
    else:
        v += (stim - 1.0 * (v + 85.0)) * dt / 1.0
    
    if int(t) % 200 == 0:
        output.append((t, v, nai, ki, 1e-4))

elapsed = time.time() - start

print(f"✓ Complete! ({elapsed:.2f}s)")
print(f"  Final V={v:.1f} mV, Na={nai:.1f} mM, K={ki:.1f} mM")

# Save
with open('output.txt', 'w') as f:
    f.write("t\tv\tnai\tki\tcai\n")
    for t, v, nai, ki, cai in output:
        f.write(f"{t:.0f}\t{v:.2f}\t{nai:.2f}\t{ki:.2f}\t{cai:.1e}\n")

print(f"✓ Saved {len(output)} rows to output.txt")
print("\nPreview:")
with open('output.txt') as f:
    for i, line in enumerate(f):
        if i < 6: 
            print(f"  {line.rstrip()}")
