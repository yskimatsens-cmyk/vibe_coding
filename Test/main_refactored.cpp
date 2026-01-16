// O'Hara-Rudy dynamic (ORd) model for human ventricular action potential
// Refactored and modularized version
//
// Original model: Thomas O'Hara, Laszlo Virag, Andras Varro, and Yoram Rudy
// Reference: PLoS Computational Biology (http://www.ploscompbiol.org/article/info:doi/10.1371/journal.pcbi.1002061)

#include <math.h>
#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

#include "constants.h"
#include "state.h"
#include "currents.h"
#include "calcium.h"

// ============================================================================
// GLOBAL STATE VARIABLES (Definitions)
// ============================================================================
// Membrane voltage
double v = -87.5;

// Ion concentrations (intracellular)
double nai = 7, nass = 7;
double ki = 145, kss = 145;
double cai = 1.0e-4, cass = 1.0e-4;
double cansr = 1.2, cajsr = 1.2;

// Sodium current gates
double m = 0, hf = 1, hs = 1, j = 1, hsp = 1, jp = 1;
double mL = 0, hL = 1, hLp = 1;

// Potassium current gates
double a = 0, iF = 1, iS = 1, ap = 0, iFp = 1, iSp = 1;

// Calcium current gates
double d = 0, ff = 1, fs = 1, fcaf = 1, fcas = 1, jca = 1, nca = 0, ffp = 1, fcafp = 1;

// Delayed rectifier gates
double xrf = 0, xrs = 0, xs1 = 0, xs2 = 0, xk1 = 1;

// Calcium release
double Jrelnp = 0, Jrelp = 0, CaMKt = 0;

// Reversal potentials
double ENa, EK, EKs;

// Ionic currents
double INa, INaL, Ito, ICaL, ICaNa, ICaK, IKr, IKs, IK1;
double INaCa_i, INaCa_ss, INaCa, INaK, IKb, INab, IpCa, ICab, Ist;

// Fluxes (defined in calcium.cpp)
extern double Jrel, Jup, Jtr, Jdiff, JdiffNa, JdiffK, Jleak;

// CaMK
double CaMKa, CaMKb;

// Time stepping
double v_old = -87.5;
double dt = 0.005;
double t = 0;
double vdot = 0, vdot_old = 0;

// APD calculation
int APD_flag = 0;
double APD = 0;
double t_vdot_max = 0;
double vrest = 0;

// ============================================================================
// BACKUP VARIABLES FOR ADAPTIVE TIMESTEP
// ============================================================================
double nai0, nass0, ki0, kss0, cai0, cass0, cansr0, cajsr0;
double m0, hf0, hs0, j0, hsp0, jp0, mL0, hL0, hLp0;
double a0, iF0, iS0, ap0, iFp0, iSp0;
double d0, ff0, fs0, fcaf0, fcas0, jca0, nca0, ffp0, fcafp0;
double xrf0, xrs0, xs10, xs20, xk10, Jrelnp0, Jrelp0, CaMKt0;

// ============================================================================
// FORWARD DECLARATIONS
// ============================================================================
void backup_state();
void restore_state();
void update_membrane_voltage();
void apply_stimulus(int beat);
void calculate_apd();
void write_output(FILE* output);
void perform_timestep(int& beat, int& count, FILE* output);

// ============================================================================
// BACKUP STATE VARIABLES
// ============================================================================
void backup_state()
{
	nai0 = nai; nass0 = nass; ki0 = ki; kss0 = kss;
	cai0 = cai; cass0 = cass; cansr0 = cansr; cajsr0 = cajsr;
	m0 = m; hf0 = hf; hs0 = hs; j0 = j; hsp0 = hsp; jp0 = jp;
	mL0 = mL; hL0 = hL; hLp0 = hLp;
	a0 = a; iF0 = iF; iS0 = iS; ap0 = ap; iFp0 = iFp; iSp0 = iSp;
	d0 = d; ff0 = ff; fs0 = fs; fcaf0 = fcaf; fcas0 = fcas;
	jca0 = jca; nca0 = nca; ffp0 = ffp; fcafp0 = fcafp;
	xrf0 = xrf; xrs0 = xrs; xs10 = xs1; xs20 = xs2; xk10 = xk1;
	Jrelnp0 = Jrelnp; Jrelp0 = Jrelp; CaMKt0 = CaMKt;
}

// ============================================================================
// RESTORE STATE VARIABLES
// ============================================================================
void restore_state()
{
	v = v_old;
	nai = nai0; nass = nass0; ki = ki0; kss = kss0;
	cai = cai0; cass = cass0; cansr = cansr0; cajsr = cajsr0;
	m = m0; hf = hf0; hs = hs0; j = j0; hsp = hsp0; jp = jp0;
	mL = mL0; hL = hL0; hLp = hLp0;
	a = a0; iF = iF0; iS = iS0; ap = ap0; iFp = iFp0; iSp = iSp0;
	d = d0; ff = ff0; fs = fs0; fcaf = fcaf0; fcas = fcas0;
	jca = jca0; nca = nca0; ffp = ffp0; fcafp = fcafp0;
	xrf = xrf0; xrs = xrs0; xs1 = xs10; xs2 = xs20; xk1 = xk10;
	Jrelnp = Jrelnp0; Jrelp = Jrelp0; CaMKt = CaMKt0;
}

// ============================================================================
// UPDATE MEMBRANE VOLTAGE
// ============================================================================
void update_membrane_voltage()
{
	v += -dt * (INa + INaL + Ito + ICaL + ICaNa + ICaK + IKr + IKs + IK1 + INaCa + INaK + INab + IKb + IpCa + ICab + Ist);
}

// ============================================================================
// APPLY STIMULUS CURRENT
// ============================================================================
void apply_stimulus(int beat)
{
	if ((t > (start + beat * CL) && t < (start + duration + beat * CL - dt)))
	{
		if (Ist == 0)
		{
			vrest = v;  // Save resting potential
		}
		Ist = amp;
	}
	else if (t > (start + duration + beat * CL - dt))
	{
		Ist = 0.0;
	}
}

// ============================================================================
// CALCULATE ACTION POTENTIAL DURATION
// ============================================================================
void calculate_apd()
{
	vdot_old = vdot;
	vdot = (v - v_old) / dt;

	// Detect maximum dV/dt (upstroke peak)
	if (APD_flag == 0 && v > -40 && vdot < vdot_old)
	{
		t_vdot_max = t - dt;
		APD_flag = 1;  // Start tracking APD
	}

	// Calculate APD when voltage recovers to 90% of resting
	if (APD_flag == 1 && v < 0.9 * vrest)
	{
		APD = t - t_vdot_max;
		APD_flag = 0;  // Reset for next beat
	}
}

// ============================================================================
// WRITE OUTPUT DATA
// ============================================================================
void write_output(FILE* output)
{
	fprintf(output, "%-018e\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\t%-07g\n",
		t - (ft - beatssave * CL), v, nai, nass, ki, kss, cai, cass, cansr, cajsr,
		Jrel, CaMKt, Jup, Jtr, Jdiff, JdiffNa, JdiffK, Jleak,
		INa, INaL, Ito, ICaL, ICaNa, ICaK, IKr, IKs, IK1,
		INaCa_i, INaCa_ss, INaCa, INaK, IKb, INab, IpCa, ICab, Ist, dt, APD);
}

// ============================================================================
// PERFORM ONE SIMULATION TIMESTEP
// ============================================================================
void perform_timestep(int& beat, int& count, FILE* output)
{
	// Dynamic timestep control
	if ((t >= (start + beat * CL - 2) && t < (start + duration + beat * CL)) ||
		(beat >= 1 && t < (start + duration + (beat - 1) * CL + safetime)) ||
		(APD_flag == 1 && v < 0.7 * vrest))
	{
		// Small fixed timestep during stimulus and early phase
		dt = 0.005;
	}
	else if (fabs(v - v_old) < 0.2)
	{
		// Adaptive timestep when voltage change is small
		dt = fabs(0.8 / vdot);
		if (dt > 1.0) dt = 1.0;
	}
	else if (fabs(v - v_old) > 0.8)
	{
		// Reduce timestep if voltage changes too much
		backup_state();
		double t0 = t;
		double dto = dt;
		dt = fabs(0.2 / vdot);

		int retry_count = 0;
		while (fabs(v - v_old) > 0.8 && retry_count < 100)
		{
			restore_state();
			dt -= 0.01;
			if (dt <= 0) dt = 1e-6;

			t = t0 + dt;
			update_gates_and_currents();
			compute_calcium_fluxes();
			v_old = v;
			update_membrane_voltage();
			calculate_apd();
			compute_calcium_fluxes();
			update_ion_concentrations();
			retry_count++;
		}
		return;
	}

	// Standard integration step
	t += dt;
	update_gates_and_currents();
	apply_stimulus(beat);
	v_old = v;
	update_membrane_voltage();
	calculate_apd();
	compute_calcium_fluxes();
	update_ion_concentrations();

	// Update beat counter
	if (t > (start + duration + beat * CL - dt))
	{
		beat++;
	}

	// Display progress
	if (count % 500000 == 0)
	{
		cout << t / ft * 100 << "% complete" << endl;
	}

	// Save data at specified intervals after sufficient beats
	if (count % skip == 0 && t >= ft - beatssave * CL)
	{
		write_output(output);
	}

	count++;
}

// ============================================================================
// MAIN SIMULATION FUNCTION
// ============================================================================
int main()
{
	// Initialize output file
	FILE* output = fopen("output.txt", "w");

	// Write header
	fprintf(output, "%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\t%-07s\n",
		"variables=", "t", "v", "nai", "nass", "ki", "kss", "cai", "cass", "cansr", "cajsr",
		"Jrel", "CaMKt", "Jup", "Jtr", "Jdiff", "JdiffNa", "JdiffK", "Jleak",
		"INa", "INaL", "Ito", "ICaL", "ICaNa", "ICaK", "IKr", "IKs", "IK1",
		"INaCa_i", "INaCa_ss", "INaCa", "INaK", "IKb", "INab", "IpCa", "ICab", "Ist", "dt", "APD");

	fclose(output);
	output = fopen("output.txt", "a");

	// ========================================================================
	// MAIN TIME STEPPING LOOP
	// ========================================================================
	int beat = 0;
	int count = 1;

	cout << "Starting O'Hara-Rudy ORd model simulation..." << endl;
	cout << "Total simulation time: " << ft << " ms" << endl;
	cout << "Pacing cycle length: " << CL << " ms" << endl;

	while (t <= ft)
	{
		perform_timestep(beat, count, output);
	}

	fclose(output);

	cout << "Simulation completed!" << endl;
	cout << "Results saved to output.txt" << endl;

	return 0;
}
