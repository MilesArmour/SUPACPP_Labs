#include <iostream>
#include <cmath>
#include "CustomFunctions.h"


// Normal Distributoin

NormalFunction::NormalFunction(double range_min, double range_max, std::string outfile, double mu, double sigma)
  : FiniteFunction(range_min, range_max, outfile){
  m_mu = mu;
  m_sigma = 1.0;
  this->setSigma(sigma); //validity check
}

void NormalFunction::setMu(double mu) {m_mu = mu;}
void NormalFunction::setSigma(double sigma){
  if (sigma <= 0.0){
    std::cout << "NormalFunction: sigma must be > 0 (got " << sigma << "), keeping " << m_sigma << std::endl;
    return;
  }
  m_sigma = sigma;
}

double NormalFunction::mu() {return m_mu;}
double NormalFunction::sigma() {return m_sigma;}

double NormalFunction::callFunction(double x){
  double z = (x - m_mu)/m_sigma;
  return std::exp(-0.5*z*z)/(m_sigma*std::sqrt(2.0*M_PI));
}

void NormalFunction::printInfo(){
  std::cout << "--- Normal ---" << std::endl;
  this->FiniteFunction::printInfo(); //Range, integral and name
  std::cout << "mu: " << m_mu << ", sigma: " << m_sigma << std::endl;
}




// Cauchy-Lorentz Distribution

CauchyLorentzFunction::CauchyLorentzFunction(double range_min, double range_max, std::string outfile, double x0, double gamma)
  : FiniteFunction(range_min, range_max, outfile){

  m_x0 = x0;
  m_gamma = 1.0;
  this->setGamma(gamma);
}

void CauchyLorentzFunction::setX0(double x0) {m_x0 = x0;}
void CauchyLorentzFunction::setGamma(double gamma){
  if (gamma <= 0.0){

    std::cout << "CauchyLorentzFunction: gamma must be > 0 (got " << gamma << "), keeping " << m_gamma << std::endl;
    return;
  }
  m_gamma = gamma;
}
double CauchyLorentzFunction::x0() {return m_x0;}
double CauchyLorentzFunction::gamma() {return m_gamma;}

double CauchyLorentzFunction::callFunction(double x){
  double z = (x - m_x0)/m_gamma;
  return 1.0/(M_PI*m_gamma*(1.0 + z*z));
}

void CauchyLorentzFunction::printInfo(){
  std::cout << "--- Cauchy-Lorentz ---" << std::endl;
  this->FiniteFunction::printInfo();
  std::cout << "x0: " << m_x0 << ", gamma: " << m_gamma << std::endl;
}





// Crystal Ball Distribution

CrystalBallFunction::CrystalBallFunction(double range_min, double range_max, std::string outfile,
                                         double xbar, double sigma, double alpha, double n)
  : FiniteFunction(range_min, range_max, outfile){
  //Safe defaults first, so that a rejected parameter leaves a valid object
  m_xbar = xbar;
  m_sigma = 1.0;
  m_alpha = 1.0;
  m_n = 2.0;
  updateConstants();
  this->setSigma(sigma);
  this->setAlpha(alpha);
  this->setN(n);
}

void CrystalBallFunction::setXbar(double xbar) {m_xbar = xbar;}
void CrystalBallFunction::setSigma(double sigma){
  if (sigma <= 0.0){
    std::cout << "CrystalBallFunction: sigma must be > 0 (got " << sigma << "), keeping " << m_sigma << std::endl;
    return;
  }

  m_sigma = sigma;
  updateConstants();
}
void CrystalBallFunction::setAlpha(double alpha){
  if (alpha <= 0.0){
    std::cout << "CrystalBallFunction: alpha must be > 0 (got " << alpha << "), keeping " << m_alpha << std::endl;
    return;
  }
  m_alpha = alpha;
  updateConstants();
}
void CrystalBallFunction::setN(double n){
  if (n <= 1.0){
    std::cout << "CrystalBallFunction: n must be > 1 (got " << n << "), keeping " << m_n << std::endl;
    return;
  }
  m_n = n;
  updateConstants();
}

double CrystalBallFunction::xbar() {return m_xbar;}
double CrystalBallFunction::sigma() {return m_sigma;}
double CrystalBallFunction::alpha() {return m_alpha;}
double CrystalBallFunction::n() {return m_n;}

//A, B and the normalisation N
void CrystalBallFunction::updateConstants(){
  double absAlpha = std::fabs(m_alpha);
  double expTerm = std::exp(-0.5*absAlpha*absAlpha);
  m_A = std::pow(m_n/absAlpha, m_n)*expTerm;
  m_B = m_n/absAlpha - absAlpha;
  double C = (m_n/absAlpha)*(1.0/(m_n - 1.0))*expTerm;
  double D = std::sqrt(M_PI/2.0)*(1.0 + std::erf(absAlpha/std::sqrt(2.0)));
  m_N = 1.0/(m_sigma*(C + D));
}

double CrystalBallFunction::callFunction(double x){
  double z = (x - m_xbar)/m_sigma;
  if (z > -m_alpha){
    return m_N*std::exp(-0.5*z*z); //Gaussian
  }

  return m_N*m_A*std::pow(m_B - z, -m_n); //Power-law tail
}


void CrystalBallFunction::printInfo(){
  std::cout << "--- Crystal Ball ---" << std::endl;
  this->FiniteFunction::printInfo();
  std::cout << "xbar: " << m_xbar << ", sigma: " << m_sigma
            << ", alpha: " << m_alpha << ", n: " << m_n << std::endl;
}

