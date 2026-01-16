#include "currents.h"
#include "state.h"
#include "constants.h"
#include <math.h>

// Declare global variables that are defined in main.cpp
double v = -87.5;
double nai = 7;
double nass = 7;
double ki = 145;
double kss = 145;
double cai = 1.0e-4;
double cass = 1.0e-4;
double cansr = 1.2;
double cajsr = 1.2;
double m = 0, hf = 1, hs = 1, j = 1, hsp = 1, jp = 1;
double mL = 0, hL = 1, hLp = 1;
double a = 0, iF = 1, iS = 1, ap = 0, iFp = 1, iSp = 1;
double d = 0, ff = 1, fs = 1, fcaf = 1, fcas = 1, jca = 1, nca = 0, ffp = 1, fcafp = 1;
double xrf = 0, xrs = 0, xs1 = 0, xs2 = 0, xk1 = 1;
double Jrelnp = 0, Jrelp = 0, CaMKt = 0;
double ENa, EK, EKs;
double INa, INaL, Ito, ICaL, ICaNa, ICaK, IKr, IKs, IK1;
double INaCa_i, INaCa_ss, INaCa, INaK, IKb, INab, IpCa, ICab, Ist;
double CaMKa, CaMKb;
double v_old = -87.5;
double dt = 0.005;
double t = 0;
double vdot = 0;
double vdot_old = 0;
int APD_flag = 0;
double APD = 0;
double t_vdot_max = 0;
double vrest = 0;

// ============================================================================
// COMPUTE NERNST REVERSAL POTENTIALS
// ============================================================================
void compute_reversal_potentials()
{
	ENa = (R * T / F) * log(nao / nai);
	EK = (R * T / F) * log(ko / ki);
	EKs = (R * T / F) * log((ko + 0.01833 * nao) / (ki + 0.01833 * nai));
}

// ============================================================================
// COMPUTE SODIUM CURRENTS (INa, INaL)
// ============================================================================
void compute_sodium_currents()
{
	double vffrt = v * F * F / (R * T);
	double vfrt = v * F / (R * T);

	// Fast sodium current (INa)
	double mss = 1.0 / (1.0 + exp((-(v + 39.57)) / 9.871));
	double tm = 1.0 / (6.765 * exp((v + 11.64) / 34.77) + 8.552 * exp(-(v + 77.42) / 5.955));
	m = mss - (mss - m) * exp(-dt / tm);

	double hss = 1.0 / (1 + exp((v + 82.90) / 6.086));
	double thf = 1.0 / (1.432e-5 * exp(-(v + 1.196) / 6.285) + 6.149 * exp((v + 0.5096) / 20.27));
	double ths = 1.0 / (0.009794 * exp(-(v + 17.95) / 28.05) + 0.3343 * exp((v + 5.730) / 56.66));
	double Ahf = 0.99;
	double Ahs = 1.0 - Ahf;
	hf = hss - (hss - hf) * exp(-dt / thf);
	hs = hss - (hss - hs) * exp(-dt / ths);
	double h = Ahf * hf + Ahs * hs;

	double jss = hss;
	double tj = 2.038 + 1.0 / (0.02136 * exp(-(v + 100.6) / 8.281) + 0.3052 * exp((v + 0.9941) / 38.45));
	j = jss - (jss - j) * exp(-dt / tj);

	double hssp = 1.0 / (1 + exp((v + 89.1) / 6.086));
	double thsp = 3.0 * ths;
	hsp = hssp - (hssp - hsp) * exp(-dt / thsp);
	double hp = Ahf * hf + Ahs * hsp;

	double tjp = 1.46 * tj;
	jp = jss - (jss - jp) * exp(-dt / tjp);

	double GNa = 75;
	double fINap = (1.0 / (1.0 + KmCaMK / CaMKa));
	INa = GNa * (v - ENa) * m * m * m * ((1.0 - fINap) * h * j + fINap * hp * jp);

	// Late sodium current (INaL)
	double mLss = 1.0 / (1.0 + exp((-(v + 42.85)) / 5.264));
	double tmL = tm;
	mL = mLss - (mLss - mL) * exp(-dt / tmL);

	double hLss = 1.0 / (1.0 + exp((v + 87.61) / 7.488));
	double thL = 200.0;
	hL = hLss - (hLss - hL) * exp(-dt / thL);

	double hLssp = 1.0 / (1.0 + exp((v + 93.81) / 7.488));
	double thLp = 3.0 * thL;
	hLp = hLssp - (hLssp - hLp) * exp(-dt / thLp);

	double GNaL = 0.0075;
	if (celltype == 1) GNaL *= 0.6;

	double fINaLp = (1.0 / (1.0 + KmCaMK / CaMKa));
	INaL = GNaL * (v - ENa) * mL * ((1.0 - fINaLp) * hL + fINaLp * hLp);
}

// ============================================================================
// COMPUTE TRANSIENT OUTWARD POTASSIUM CURRENT (Ito)
// ============================================================================
void compute_ito_current()
{
	double ass = 1.0 / (1.0 + exp((-(v - 14.34)) / 14.82));
	double ta = 1.0515 / (1.0 / (1.2089 * (1.0 + exp(-(v - 18.4099) / 29.3814))) + 3.5 / (1.0 + exp((v + 100.0) / 29.3814)));
	a = ass - (ass - a) * exp(-dt / ta);

	double iss = 1.0 / (1.0 + exp((v + 43.94) / 5.711));
	double delta_epi = (celltype == 1) ? (1.0 - (0.95 / (1.0 + exp((v + 70.0) / 5.0)))) : 1.0;

	double tiF = 4.562 + 1 / (0.3933 * exp((-(v + 100.0)) / 100.0) + 0.08004 * exp((v + 50.0) / 16.59));
	double tiS = 23.62 + 1 / (0.001416 * exp((-(v + 96.52)) / 59.05) + 1.780e-8 * exp((v + 114.1) / 8.079));
	tiF *= delta_epi;
	tiS *= delta_epi;

	double AiF = 1.0 / (1.0 + exp((v - 213.6) / 151.2));
	double AiS = 1.0 - AiF;
	iF = iss - (iss - iF) * exp(-dt / tiF);
	iS = iss - (iss - iS) * exp(-dt / tiS);

	double assp = 1.0 / (1.0 + exp((-(v - 24.34)) / 14.82));
	ap = assp - (assp - ap) * exp(-dt / ta);

	double dti_develop = 1.354 + 1.0e-4 / (exp((v - 167.4) / 15.89) + exp(-(v - 12.23) / 0.2154));
	double dti_recover = 1.0 - 0.5 / (1.0 + exp((v + 70.0) / 20.0));
	double tiFp = dti_develop * dti_recover * tiF;
	double tiSp = dti_develop * dti_recover * tiS;
	iFp = iss - (iss - iFp) * exp(-dt / tiFp);
	iSp = iss - (iss - iSp) * exp(-dt / tiSp);

	double i = AiF * iF + AiS * iS;
	double ip = AiF * iFp + AiS * iSp;

	double Gto = 0.02;
	if (celltype == 1 || celltype == 2) Gto *= 4.0;

	double fItop = (1.0 / (1.0 + KmCaMK / CaMKa));
	Ito = Gto * (v - EK) * ((1.0 - fItop) * a * i + fItop * ap * ip);
}

// ============================================================================
// COMPUTE CALCIUM CURRENTS (ICaL, ICaNa, ICaK)
// ============================================================================
void compute_calcium_currents()
{
	double vffrt = v * F * F / (R * T);
	double vfrt = v * F / (R * T);

	// L-type calcium channel activation gate (d)
	double dss = 1.0 / (1.0 + exp((-(v + 3.940)) / 4.230));
	double td = 0.6 + 1.0 / (exp(-0.05 * (v + 6.0)) + exp(0.09 * (v + 14.0)));
	d = dss - (dss - d) * exp(-dt / td);

	// Calcium-dependent inactivation gates (f, fcaf, fcas)
	double fss = 1.0 / (1.0 + exp((v + 19.58) / 3.696));
	double tff = 7.0 + 1.0 / (0.0045 * exp(-(v + 20.0) / 10.0) + 0.0045 * exp((v + 20.0) / 10.0));
	double tfs = 1000.0 + 1.0 / (0.000035 * exp(-(v + 5.0) / 4.0) + 0.000035 * exp((v + 5.0) / 6.0));
	double Aff = 0.6, Afs = 1.0 - Aff;
	ff = fss - (fss - ff) * exp(-dt / tff);
	fs = fss - (fss - fs) * exp(-dt / tfs);

	double fcass = fss;
	double tfcaf = 7.0 + 1.0 / (0.04 * exp(-(v - 4.0) / 7.0) + 0.04 * exp((v - 4.0) / 7.0));
	double tfcas = 100.0 + 1.0 / (0.00012 * exp(-v / 3.0) + 0.00012 * exp(v / 7.0));
	double Afcaf = 0.3 + 0.6 / (1.0 + exp((v - 10.0) / 10.0));
	double Afcas = 1.0 - Afcaf;
	fcaf = fcass - (fcass - fcaf) * exp(-dt / tfcaf);
	fcas = fcass - (fcass - fcas) * exp(-dt / tfcas);

	double tjca = 75.0;
	jca = fcass - (fcass - jca) * exp(-dt / tjca);

	double tffp = 2.5 * tff;
	ffp = fss - (fss - ffp) * exp(-dt / tffp);
	double tfcafp = 2.5 * tfcaf;
	fcafp = fcass - (fcass - fcafp) * exp(-dt / tfcafp);

	// Calcium-dependent inactivation
	double Kmn = 0.002;
	double k2n = 1000.0, km2n = jca * 1.0;
	double anca = 1.0 / (k2n / km2n + pow(1.0 + Kmn / cass, 4.0));
	nca = anca * k2n / km2n - (anca * k2n / km2n - nca) * exp(-km2n * dt);

	// Calcium current calculation
	double PhiCaL = 4.0 * vffrt * (cass * exp(2.0 * vfrt) - 0.341 * cao) / (exp(2.0 * vfrt) - 1.0);
	double PhiCaNa = 1.0 * vffrt * (0.75 * nass * exp(1.0 * vfrt) - 0.75 * nao) / (exp(1.0 * vfrt) - 1.0);
	double PhiCaK = 1.0 * vffrt * (0.75 * kss * exp(1.0 * vfrt) - 0.75 * ko) / (exp(1.0 * vfrt) - 1.0);

	double PCa = 0.0001;
	if (celltype == 1) PCa *= 1.2;
	else if (celltype == 2) PCa *= 2.5;

	double PCap = 1.1 * PCa;
	double PCaNa = 0.00125 * PCa, PCaK = 3.574e-4 * PCa;
	double PCaNap = 0.00125 * PCap, PCaKp = 3.574e-4 * PCap;

	double f = Aff * ff + Afs * fs;
	double fca = Afcaf * fcaf + Afcas * fcas;
	double fp = Aff * ffp + Afs * fs;
	double fcap = Afcaf * fcafp + Afcas * fcas;

	double fICaLp = (1.0 / (1.0 + KmCaMK / CaMKa));
	ICaL = (1.0 - fICaLp) * PCa * PhiCaL * d * (f * (1.0 - nca) + jca * fca * nca) +
	       fICaLp * PCap * PhiCaL * d * (fp * (1.0 - nca) + jca * fcap * nca);
	ICaNa = (1.0 - fICaLp) * PCaNa * PhiCaNa * d * (f * (1.0 - nca) + jca * fca * nca) +
	        fICaLp * PCaNap * PhiCaNa * d * (fp * (1.0 - nca) + jca * fcap * nca);
	ICaK = (1.0 - fICaLp) * PCaK * PhiCaK * d * (f * (1.0 - nca) + jca * fca * nca) +
	       fICaLp * PCaKp * PhiCaK * d * (fp * (1.0 - nca) + jca * fcap * nca);
}

// ============================================================================
// COMPUTE DELAYED RECTIFIER POTASSIUM CURRENTS (IKr, IKs)
// ============================================================================
void compute_delayed_rectifier_currents()
{
	// Rapid delayed rectifier (IKr)
	double xrss = 1.0 / (1.0 + exp((-(v + 8.337)) / 6.789));
	double txrf = 12.98 + 1.0 / (0.3652 * exp((v - 31.66) / 3.869) + 4.123e-5 * exp((-(v - 47.78)) / 20.38));
	double txrs = 1.865 + 1.0 / (0.06629 * exp((v - 34.70) / 7.355) + 1.128e-5 * exp((-(v - 29.74)) / 25.94));
	double Axrf = 1.0 / (1.0 + exp((v + 54.81) / 38.21));
	double Axrs = 1.0 - Axrf;
	xrf = xrss - (xrss - xrf) * exp(-dt / txrf);
	xrs = xrss - (xrss - xrs) * exp(-dt / txrs);
	double xr = Axrf * xrf + Axrs * xrs;
	double rkr = 1.0 / (1.0 + exp((v + 55.0) / 75.0)) * 1.0 / (1.0 + exp((v - 10.0) / 30.0));

	double GKr = 0.046;
	if (celltype == 1) GKr *= 1.3;
	else if (celltype == 2) GKr *= 0.8;
	IKr = GKr * sqrt(ko / 5.4) * xr * rkr * (v - EK);

	// Slow delayed rectifier (IKs)
	double xs1ss = 1.0 / (1.0 + exp((-(v + 11.60)) / 8.932));
	double txs1 = 817.3 + 1.0 / (2.326e-4 * exp((v + 48.28) / 17.80) + 0.001292 * exp((-(v + 210.0)) / 230.0));
	xs1 = xs1ss - (xs1ss - xs1) * exp(-dt / txs1);
	double xs2ss = xs1ss;
	double txs2 = 1.0 / (0.01 * exp((v - 50.0) / 20.0) + 0.0193 * exp((-(v + 66.54)) / 31.0));
	xs2 = xs2ss - (xs2ss - xs2) * exp(-dt / txs2);

	double KsCa = 1.0 + 0.6 / (1.0 + pow(3.8e-5 / cai, 1.4));
	double GKs = 0.0034;
	if (celltype == 1) GKs *= 1.4;
	IKs = GKs * KsCa * xs1 * xs2 * (v - EKs);
}

// ============================================================================
// COMPUTE INWARD RECTIFIER POTASSIUM CURRENT (IK1)
// ============================================================================
void compute_inward_rectifier_current()
{
	double xk1ss = 1.0 / (1.0 + exp(-(v + 2.5538 * ko + 144.59) / (1.5692 * ko + 3.8115)));
	double txk1 = 122.2 / (exp((-(v + 127.2)) / 20.36) + exp((v + 236.8) / 69.33));
	xk1 = xk1ss - (xk1ss - xk1) * exp(-dt / txk1);
	double rk1 = 1.0 / (1.0 + exp((v + 105.8 - 2.6 * ko) / 9.493));

	double GK1 = 0.1908;
	if (celltype == 1) GK1 *= 1.2;
	else if (celltype == 2) GK1 *= 1.3;
	IK1 = GK1 * sqrt(ko) * rk1 * xk1 * (v - EK);
}

// ============================================================================
// COMPUTE Na+/Ca2+ EXCHANGER CURRENT (INaCa)
// ============================================================================
void compute_naca_exchanger()
{
	// Helper parameters
	double kna1 = 15.0, kna2 = 5.0, kna3 = 88.12, kasymm = 12.5;
	double wna = 6.0e4, wca = 6.0e4, wnaca = 5.0e3;
	double kcaon = 1.5e6, kcaoff = 5.0e3;
	double qna = 0.5224, qca = 0.1670;
	double hca = exp((qca * v * F) / (R * T));
	double hna = exp((qna * v * F) / (R * T));

	// Cytoplasmic Na+/Ca2+ exchange
	double h1 = 1 + nai / kna3 * (1 + hna);
	double h2 = (nai * hna) / (kna3 * h1);
	double h3 = 1.0 / h1;
	double h4 = 1.0 + nai / kna1 * (1 + nai / kna2);
	double h5 = nai * nai / (h4 * kna1 * kna2);
	double h6 = 1.0 / h4;
	double h7 = 1.0 + nao / kna3 * (1.0 + 1.0 / hna);
	double h8 = nao / (kna3 * hna * h7);
	double h9 = 1.0 / h7;
	double h10 = kasymm + 1.0 + nao / kna1 * (1.0 + nao / kna2);
	double h11 = nao * nao / (h10 * kna1 * kna2);
	double h12 = 1.0 / h10;

	double k1 = h12 * cao * kcaon;
	double k2 = kcaoff;
	double k3p = h9 * wca, k3pp = h8 * wnaca, k3 = k3p + k3pp;
	double k4p = h3 * wca / hca, k4pp = h2 * wnaca, k4 = k4p + k4pp;
	double k5 = kcaoff;
	double k6 = h6 * cai * kcaon;
	double k7 = h5 * h2 * wna;
	double k8 = h8 * h11 * wna;

	double x1 = k2 * k4 * (k7 + k6) + k5 * k7 * (k2 + k3);
	double x2 = k1 * k7 * (k4 + k5) + k4 * k6 * (k1 + k8);
	double x3 = k1 * k3 * (k7 + k6) + k8 * k6 * (k2 + k3);
	double x4 = k2 * k8 * (k4 + k5) + k3 * k5 * (k1 + k8);
	double E1 = x1 / (x1 + x2 + x3 + x4);
	double E2 = x2 / (x1 + x2 + x3 + x4);
	double E3 = x3 / (x1 + x2 + x3 + x4);
	double E4 = x4 / (x1 + x2 + x3 + x4);

	double KmCaAct = 150.0e-6;
	double allo = 1.0 / (1.0 + pow(KmCaAct / cai, 2.0));
	double zna = 1.0, zca = 2.0;
	double JncxNa = 3.0 * (E4 * k7 - E1 * k8) + E3 * k4pp - E2 * k3pp;
	double JncxCa = E2 * k2 - E1 * k1;
	double Gncx = 0.0008;
	if (celltype == 1) Gncx *= 1.1;
	else if (celltype == 2) Gncx *= 1.4;
	INaCa_i = 0.8 * Gncx * allo * (zna * JncxNa + zca * JncxCa);

	// Subspace Na+/Ca2+ exchange (similar calculation with cass and nass)
	h1 = 1 + nass / kna3 * (1 + hna);
	h2 = (nass * hna) / (kna3 * h1);
	h3 = 1.0 / h1;
	h4 = 1.0 + nass / kna1 * (1 + nass / kna2);
	h5 = nass * nass / (h4 * kna1 * kna2);
	h6 = 1.0 / h4;
	h7 = 1.0 + nao / kna3 * (1.0 + 1.0 / hna);
	h8 = nao / (kna3 * hna * h7);
	h9 = 1.0 / h7;
	h10 = kasymm + 1.0 + nao / kna1 * (1 + nao / kna2);
	h11 = nao * nao / (h10 * kna1 * kna2);
	h12 = 1.0 / h10;

	k1 = h12 * cao * kcaon;
	k2 = kcaoff;
	k3p = h9 * wca, k3pp = h8 * wnaca, k3 = k3p + k3pp;
	k4p = h3 * wca / hca, k4pp = h2 * wnaca, k4 = k4p + k4pp;
	k5 = kcaoff;
	k6 = h6 * cass * kcaon;
	k7 = h5 * h2 * wna;
	k8 = h8 * h11 * wna;

	x1 = k2 * k4 * (k7 + k6) + k5 * k7 * (k2 + k3);
	x2 = k1 * k7 * (k4 + k5) + k4 * k6 * (k1 + k8);
	x3 = k1 * k3 * (k7 + k6) + k8 * k6 * (k2 + k3);
	x4 = k2 * k8 * (k4 + k5) + k3 * k5 * (k1 + k8);
	E1 = x1 / (x1 + x2 + x3 + x4);
	E2 = x2 / (x1 + x2 + x3 + x4);
	E3 = x3 / (x1 + x2 + x3 + x4);
	E4 = x4 / (x1 + x2 + x3 + x4);

	allo = 1.0 / (1.0 + pow(KmCaAct / cass, 2.0));
	JncxNa = 3.0 * (E4 * k7 - E1 * k8) + E3 * k4pp - E2 * k3pp;
	JncxCa = E2 * k2 - E1 * k1;
	INaCa_ss = 0.2 * Gncx * allo * (zna * JncxNa + zca * JncxCa);

	INaCa = INaCa_i + INaCa_ss;
}

// ============================================================================
// COMPUTE Na+/K+-ATPase CURRENT (INaK)
// ============================================================================
void compute_nak_pump()
{
	double k1p = 949.5, k1m = 182.4;
	double k2p = 687.2, k2m = 39.4;
	double k3p = 1899.0, k3m = 79300.0;
	double k4p = 639.0, k4m = 40.0;

	double Knai0 = 9.073, Knao0 = 27.78;
	double delta = -0.1550;
	double Knai = Knai0 * exp((delta * v * F) / (3.0 * R * T));
	double Knao = Knao0 * exp(((1.0 - delta) * v * F) / (3.0 * R * T));

	double Kki = 0.5, Kko = 0.3582;
	double MgADP = 0.05, MgATP = 9.8;
	double Kmgatp = 1.698e-7;
	double H = 1.0e-7;
	double eP = 4.2;
	double Khp = 1.698e-7;
	double Knap = 224.0, Kxkur = 292.0;
	double P = eP / (1.0 + H / Khp + nai / Knap + ki / Kxkur);

	double a1 = (k1p * pow(nai / Knai, 3.0)) / (pow(1.0 + nai / Knai, 3.0) + pow(1.0 + ki / Kki, 2.0) - 1.0);
	double b1 = k1m * MgADP;
	double a2 = k2p;
	double b2 = (k2m * pow(nao / Knao, 3.0)) / (pow(1.0 + nao / Knao, 3.0) + pow(1.0 + ko / Kko, 2.0) - 1.0);
	double a3 = (k3p * pow(ko / Kko, 2.0)) / (pow(1.0 + nao / Knao, 3.0) + pow(1.0 + ko / Kko, 2.0) - 1.0);
	double b3 = (k3m * P * H) / (1.0 + MgATP / Kmgatp);
	double a4 = (k4p * MgATP / Kmgatp) / (1.0 + MgATP / Kmgatp);
	double b4 = (k4m * pow(ki / Kki, 2.0)) / (pow(1.0 + nai / Knai, 3.0) + pow(1.0 + ki / Kki, 2.0) - 1.0);

	double x1 = a4 * a1 * a2 + b2 * b4 * b3 + a2 * b4 * b3 + b3 * a1 * a2;
	double x2 = b2 * b1 * b4 + a1 * a2 * a3 + a3 * b1 * b4 + a2 * a3 * b4;
	double x3 = a2 * a3 * a4 + b3 * b2 * b1 + b2 * b1 * a4 + a3 * a4 * b1;
	double x4 = b4 * b3 * b2 + a3 * a4 * a1 + b2 * a4 * a1 + b3 * b2 * a1;
	double E1 = x1 / (x1 + x2 + x3 + x4);
	double E2 = x2 / (x1 + x2 + x3 + x4);
	double E3 = x3 / (x1 + x2 + x3 + x4);
	double E4 = x4 / (x1 + x2 + x3 + x4);

	double zna = 1.0, zk = 1.0;
	double JnakNa = 3.0 * (E1 * a3 - E2 * b3);
	double JnakK = 2.0 * (E4 * b1 - E3 * a1);

	double Pnak = 30;
	if (celltype == 1) Pnak *= 0.9;
	else if (celltype == 2) Pnak *= 0.7;
	INaK = Pnak * (zna * JnakNa + zk * JnakK);
}

// ============================================================================
// COMPUTE BACKGROUND CURRENTS AND OTHER CURRENTS
// ============================================================================
void compute_background_currents()
{
	double vffrt = v * F * F / (R * T);
	double vfrt = v * F / (R * T);

	// Potassium background current (IKb)
	double xkb = 1.0 / (1.0 + exp(-(v - 14.48) / 18.34));
	double GKb = 0.003;
	if (celltype == 1) GKb *= 0.6;
	IKb = GKb * xkb * (v - EK);

	// Sodium background current (INab)
	double PNab = 3.75e-10;
	INab = PNab * vffrt * (nai * exp(vfrt) - nao) / (exp(vfrt) - 1.0);

	// Calcium background current (ICab)
	double PCab = 2.5e-8;
	ICab = PCab * 4.0 * vffrt * (cai * exp(2.0 * vfrt) - 0.341 * cao) / (exp(2.0 * vfrt) - 1.0);

	// Calcium pump current (IpCa)
	double GpCa = 0.0005;
	IpCa = GpCa * cai / (0.0005 + cai);
}

// ============================================================================
// UPDATE ALL GATES AND CURRENTS
// ============================================================================
void update_gates_and_currents()
{
	// Update CaMK activity
	CaMKb = CaMKo * (1.0 - CaMKt) / (1.0 + KmCaM / cass);
	CaMKa = CaMKb + CaMKt;

	// Compute all reversal potentials and currents
	compute_reversal_potentials();
	compute_sodium_currents();
	compute_ito_current();
	compute_calcium_currents();
	compute_delayed_rectifier_currents();
	compute_inward_rectifier_current();
	compute_naca_exchanger();
	compute_nak_pump();
	compute_background_currents();
}
