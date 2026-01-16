#include "calcium.h"
#include "state.h"
#include "constants.h"
#include <math.h>

// Declare fluxes
double Jrel, Jup, Jtr, Jdiff, JdiffNa, JdiffK, Jleak;

// ============================================================================
// COMPUTE CALCIUM RELEASE AND UPTAKE FLUXES
// ============================================================================
void compute_calcium_fluxes()
{
	// Ion diffusion between compartments
	JdiffNa = (nass - nai) / 2.0;
	JdiffK = (kss - ki) / 2.0;
	Jdiff = (cass - cai) / 0.2;

	// Calcium release from sarcoplasmic reticulum
	double bt = 4.75;
	double a_rel = 0.5 * bt;
	double Jrel_inf = a_rel * (-ICaL) / (1.0 + pow(1.5 / cajsr, 8.0));
	if (celltype == 2) Jrel_inf *= 1.7;

	double tau_rel = bt / (1.0 + 0.0123 / cajsr);
	if (tau_rel < 0.005) tau_rel = 0.005;
	Jrelnp = Jrel_inf - (Jrel_inf - Jrelnp) * exp(-dt / tau_rel);

	double btp = 1.25 * bt;
	double a_relp = 0.5 * btp;
	double Jrel_infp = a_relp * (-ICaL) / (1.0 + pow(1.5 / cajsr, 8.0));
	if (celltype == 2) Jrel_infp *= 1.7;

	double tau_relp = btp / (1.0 + 0.0123 / cajsr);
	if (tau_relp < 0.005) tau_relp = 0.005;
	Jrelp = Jrel_infp - (Jrel_infp - Jrelp) * exp(-dt / tau_relp);

	double fJrelp = (1.0 / (1.0 + KmCaMK / CaMKa));
	Jrel = (1.0 - fJrelp) * Jrelnp + fJrelp * Jrelp;

	// Calcium uptake from cytoplasm to SR
	double Jupnp = 0.004375 * cai / (cai + 0.00092);
	double Jupp = 2.75 * 0.004375 * cai / (cai + 0.00092 - 0.00017);
	if (celltype == 1)
	{
		Jupnp *= 1.3;
		Jupp *= 1.3;
	}
	double fJupp = (1.0 / (1.0 + KmCaMK / CaMKa));
	Jleak = 0.0039375 * cansr / 15.0;
	Jup = (1.0 - fJupp) * Jupnp + fJupp * Jupp - Jleak;

	// Transfer between NSR and JSR
	Jtr = (cansr - cajsr) / 100.0;
}

// ============================================================================
// UPDATE ION CONCENTRATIONS WITH BUFFERING
// ============================================================================
void update_ion_concentrations()
{
	// Update intracellular sodium concentration
	nai += dt * (-(INa + INaL + 3.0 * INaCa_i + 3.0 * INaK + INab) * Acap / (F * vmyo) + JdiffNa * vss / vmyo);
	nass += dt * (-(ICaNa + 3.0 * INaCa_ss) * Acap / (F * vss) - JdiffNa);

	// Update intracellular potassium concentration
	ki += dt * (-(Ito + IKr + IKs + IK1 + IKb + Ist - 2.0 * INaK) * Acap / (F * vmyo) + JdiffK * vss / vmyo);
	kss += dt * (-(ICaK) * Acap / (F * vss) - JdiffK);

	// Update cytoplasmic calcium concentration with buffering
	double Bcai;
	if (celltype == 1)
	{
		Bcai = 1.0 / (1.0 + 1.3 * cmdnmax * kmcmdn / pow(kmcmdn + cai, 2.0) + trpnmax * kmtrpn / pow(kmtrpn + cai, 2.0));
	}
	else
	{
		Bcai = 1.0 / (1.0 + cmdnmax * kmcmdn / pow(kmcmdn + cai, 2.0) + trpnmax * kmtrpn / pow(kmtrpn + cai, 2.0));
	}
	cai += dt * (Bcai * (-(IpCa + ICab - 2.0 * INaCa_i) * Acap / (2.0 * F * vmyo) - Jup * vnsr / vmyo + Jdiff * vss / vmyo));

	// Update subspace calcium concentration with buffering
	double Bcass = 1.0 / (1.0 + BSRmax * KmBSR / pow(KmBSR + cass, 2.0) + BSLmax * KmBSL / pow(KmBSL + cass, 2.0));
	cass += dt * (Bcass * (-(ICaL - 2.0 * INaCa_ss) * Acap / (2.0 * F * vss) + Jrel * vjsr / vss - Jdiff));

	// Update NSR calcium concentration
	cansr += dt * (Jup - Jtr * vjsr / vnsr);

	// Update JSR calcium concentration with calsequestrin buffering
	double Bcajsr = 1.0 / (1.0 + csqnmax * kmcsqn / pow(kmcsqn + cajsr, 2.0));
	cajsr += dt * (Bcajsr * (Jtr - Jrel));
}
