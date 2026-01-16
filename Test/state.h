#ifndef STATE_H
#define STATE_H

// ============================================================================
// STATE VARIABLES - Membrane Voltage
// ============================================================================
extern double v;             // Membrane voltage (mV)

// ============================================================================
// STATE VARIABLES - Ion Concentrations (intracellular)
// ============================================================================
extern double nai;             // Intracellular Na+ concentration (mM)
extern double nass;            // Na+ in subspace (mM)
extern double ki;              // Intracellular K+ concentration (mM)
extern double kss;             // K+ in subspace (mM)

// ============================================================================
// STATE VARIABLES - Calcium Concentrations
// ============================================================================
extern double cai;             // Cytoplasmic Ca2+ concentration (mM)
extern double cass;            // Subspace Ca2+ concentration (mM)
extern double cansr;           // Network SR Ca2+ concentration (mM)
extern double cajsr;           // Junctional SR Ca2+ concentration (mM)

// ============================================================================
// STATE VARIABLES - Sodium Current Gates
// ============================================================================
extern double m;               // Fast inactivation gate
extern double hf;              // Slow component of h gate
extern double hs;              // Slow component of h gate
extern double j;               // Recovery from inactivation
extern double hsp;             // h gate phosphorylated
extern double jp;              // j gate phosphorylated
extern double mL;              // Late sodium current gate
extern double hL;              // Late sodium h gate
extern double hLp;             // Late sodium h gate phosphorylated

// ============================================================================
// STATE VARIABLES - Potassium Current Gates
// ============================================================================
extern double a;               // Transient outward current activation
extern double iF;              // Transient outward current inactivation (fast)
extern double iS;              // Transient outward current inactivation (slow)
extern double ap;              // Transient outward current activation (phosphorylated)
extern double iFp;             // Transient outward fast inactivation (phosphorylated)
extern double iSp;             // Transient outward slow inactivation (phosphorylated)

// ============================================================================
// STATE VARIABLES - Calcium Current Gates
// ============================================================================
extern double d;               // L-type Ca2+ channel activation
extern double ff;              // Fast Ca2+ inactivation
extern double fs;              // Slow Ca2+ inactivation
extern double fcaf;            // Fast Ca2+ dependent inactivation
extern double fcas;            // Slow Ca2+ dependent inactivation
extern double jca;             // Ca2+ current inactivation
extern double nca;             // Ca2+ dependent inactivation
extern double ffp;             // Fast inactivation (phosphorylated)
extern double fcafp;           // Fast Ca2+ dependent inactivation (phosphorylated)

// ============================================================================
// STATE VARIABLES - Rapid and Slow Delayed Rectifier Gates
// ============================================================================
extern double xrf;             // Rapid delayed rectifier (fast)
extern double xrs;             // Rapid delayed rectifier (slow)
extern double xs1;             // Slow delayed rectifier 1
extern double xs2;             // Slow delayed rectifier 2
extern double xk1;             // Inward rectifier gate

// ============================================================================
// STATE VARIABLES - Calcium Release and Calmodulin-dependent Kinase
// ============================================================================
extern double Jrelnp;          // Ca2+ release flux (non-phosphorylated)
extern double Jrelp;           // Ca2+ release flux (phosphorylated)
extern double CaMKt;           // Calmodulin-dependent kinase activity

// ============================================================================
// COMPUTED VARIABLES - Reversal Potentials
// ============================================================================
extern double ENa, EK, EKs;    // Nernst potentials (mV)

// ============================================================================
// COMPUTED VARIABLES - Ionic Currents
// ============================================================================
extern double INa, INaL,       // Sodium currents (fast, late)
              Ito,             // Transient outward current
              ICaL, ICaNa, ICaK,  // L-type Ca2+ channel currents
              IKr, IKs, IK1,   // Potassium currents
              INaCa_i, INaCa_ss, INaCa,  // Na+/Ca2+ exchanger
              INaK,            // Na+/K+-ATPase
              IKb, INab, IpCa, ICab,  // Background and pump
              Ist;             // Stimulus current

// ============================================================================
// COMPUTED VARIABLES - Ion Fluxes and Calcium Handling
// ============================================================================
extern double Jrel, Jup, Jtr,  // Calcium fluxes
              Jdiff, JdiffNa, JdiffK,  // Ion diffusion
              Jleak;           // Calcium leak

// ============================================================================
// CaMK ACTIVITY
// ============================================================================
extern double CaMKa, CaMKb;    // CaMK active and inactive forms

// ============================================================================
// TIME STEPPING VARIABLES
// ============================================================================
extern double v_old;           // Previous voltage
extern double dt;              // Current timestep (ms)
extern double t;               // Current simulation time (ms)
extern double vdot;            // Voltage derivative (dV/dt)
extern double vdot_old;        // Previous voltage derivative

// ============================================================================
// APD CALCULATION
// ============================================================================
extern int APD_flag;           // Flag to track APD calculation
extern double APD;             // Action potential duration (ms)
extern double t_vdot_max;      // Time of maximum voltage rate
extern double vrest;           // Resting voltage

#endif // STATE_H
