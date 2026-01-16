#ifndef CONSTANTS_H
#define CONSTANTS_H

// ============================================================================
// SIMULATION PARAMETERS
// ============================================================================
const double CL = 1000;        // Pacing cycle length (ms)
const double ft = 1000 * CL;   // Final simulation time (ms)
const int skip = 10;           // Data sampling interval (every Nth timestep)
const double safetime = 25.0;  // Initial period with fixed small dt (ms)
const double beatssave = 2;    // Number of beats to save in output

// ============================================================================
// STIMULUS PARAMETERS
// ============================================================================
const double amp = -80;        // Stimulus amplitude (µA/µF)
const double start = 0;        // Stimulus start time relative to each beat (ms)
const double duration = 0.5;   // Stimulus duration (ms)

// ============================================================================
// CELL TYPE (affects conductance values)
// ============================================================================
const int celltype = 0;        // 0: endocardial, 1: epicardial, 2: midmyocardial

// ============================================================================
// EXTRACELLULAR ION CONCENTRATIONS (Constants)
// ============================================================================
const double nao = 140.0;      // Extracellular Na+ (mM)
const double cao = 1.8;        // Extracellular Ca2+ (mM)
const double ko = 5.4;         // Extracellular K+ (mM)

// ============================================================================
// BUFFER PARAMETERS - Calcium buffering proteins
// ============================================================================
const double BSRmax = 0.047;   // Buffer sites in subspace (rapid)
const double KmBSR = 0.00087;  // Dissociation constant for BSR (mM)
const double BSLmax = 1.124;   // Buffer sites in subspace (slow)
const double KmBSL = 0.0087;   // Dissociation constant for BSL (mM)
const double cmdnmax = 0.05;   // Calmodulin buffer sites
const double kmcmdn = 0.00238; // Calmodulin dissociation constant (mM)
const double trpnmax = 0.07;   // Troponin buffer sites
const double kmtrpn = 0.0005;  // Troponin dissociation constant (mM)
const double csqnmax = 10.0;   // Calsequestrin buffer sites in JSR
const double kmcsqn = 0.8;     // Calsequestrin dissociation constant (mM)

// ============================================================================
// CaMK PARAMETERS - Calmodulin-dependent kinase parameters
// ============================================================================
const double aCaMK = 0.05;     // CaMK activation rate
const double bCaMK = 0.00068;  // CaMK inactivation rate
const double CaMKo = 0.05;     // Basal CaMK activity
const double KmCaM = 0.0015;   // Ca2+/CaM dissociation constant (mM)
const double KmCaMK = 0.15;    // CaMK dissociation constant

// ============================================================================
// PHYSICAL CONSTANTS
// ============================================================================
const double R = 8314.0;       // Gas constant (J/(kmol·K))
const double T = 310.0;        // Temperature (K, 37°C)
const double F = 96485.0;      // Faraday's constant (C/kmol)

// ============================================================================
// CELL GEOMETRY PARAMETERS
// ============================================================================
const double L = 0.01;         // Cell length (cm)
const double rad = 0.0011;     // Cell radius (cm)
const double vcell = 1000 * 3.14 * rad * rad * L;      // Total cell volume (pL)
const double Ageo = 2 * 3.14 * rad * rad + 2 * 3.14 * rad * L;  // Geometric surface area (cm²)
const double Acap = 2 * Ageo;  // Capacitive surface area (cm²)
const double vmyo = 0.68 * vcell;   // Myoplasm volume (pL)
const double vmito = 0.26 * vcell;  // Mitochondrial volume (pL)
const double vsr = 0.06 * vcell;    // Sarcoplasmic reticulum volume (pL)
const double vnsr = 0.0552 * vcell; // Network SR volume (pL)
const double vjsr = 0.0048 * vcell; // Junctional SR volume (pL)
const double vss = 0.02 * vcell;    // Subspace volume (pL)

#endif // CONSTANTS_H
