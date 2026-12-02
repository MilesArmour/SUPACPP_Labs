#pragma once
#include <string>
#include "FiniteFunctions.h"

//Normal Distributoin: f(x) = 1/(sigma*sqrt(2*pi)) * exp(-0.5*((x-mu)/sigma)^2)
class NormalFunction : public FiniteFunction{

public:
  NormalFunction(double range_min, double range_max, std::string outfile, double mu, double sigma);
  void setMu(double mu);
  void setSigma(double sigma); //sigma must be > 0
  double mu();
  double sigma();
  double callFunction(double x) override;
  void printInfo() override;

private:
  double m_mu;
  double m_sigma;
};


//Cauchy-Lorentz: f(x) = 1/(pi*gamma*(1+((x-x0)/gamma)^2)), gamma > 0
class CauchyLorentzFunction : public FiniteFunction{

public:
  CauchyLorentzFunction(double range_min, double range_max, std::string outfile, double x0, double gamma);
  void setX0(double x0);
  void setGamma(double gamma); //gamma must be > 0
  double x0();
  double gamma();
  double callFunction(double x) override;
  void printInfo() override;

private:
  double m_x0;
  double m_gamma;
};

//Crystal Ball: Gaussian core
// (Requires n > 1, alpha > 0, sigma > 0)

class CrystalBallFunction : public FiniteFunction{
public:
  CrystalBallFunction(double range_min, double range_max, std::string outfile,
                      double xbar, double sigma, double alpha, double n);
  void setXbar(double xbar);
  void setSigma(double sigma);
  void setAlpha(double alpha);
  void setN(double n);
  double xbar();
  double sigma();
  double alpha();
  double n();
  double callFunction(double x) override;
  void printInfo() override;
  
private:
  double m_xbar;
  double m_sigma;
  double m_alpha;
  double m_n;
  //Derived constants, recomped as needed
  double m_A;
  double m_B;
  double m_N;
  void updateConstants();
};
