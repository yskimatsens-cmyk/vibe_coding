#ifndef CURRENTS_H
#define CURRENTS_H

// ============================================================================
// IONIC CURRENT CALCULATION FUNCTIONS
// ============================================================================

// Compute Nernst reversal potentials
void compute_reversal_potentials();

// Compute sodium currents (INa, INaL)
void compute_sodium_currents();

// Compute transient outward potassium current (Ito)
void compute_ito_current();

// Compute calcium currents (ICaL, ICaNa, ICaK)
void compute_calcium_currents();

// Compute delayed rectifier potassium currents (IKr, IKs)
void compute_delayed_rectifier_currents();

// Compute inward rectifier potassium current (IK1)
void compute_inward_rectifier_current();

// Compute Na+/Ca2+ exchanger current (INaCa)
void compute_naca_exchanger();

// Compute Na+/K+-ATPase current (INaK)
void compute_nak_pump();

// Compute background currents and other currents
void compute_background_currents();

// Main function to update all gates and currents
void update_gates_and_currents();

#endif // CURRENTS_H
