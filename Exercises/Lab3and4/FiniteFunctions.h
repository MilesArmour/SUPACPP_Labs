#include <string>
#include <vector>
#include "gnuplot-iostream.h"

#pragma once //Replacement for IFNDEF

class FiniteFunction{

public:
  FiniteFunction(); //Empty constructor
  FiniteFunction(double range_min, double range_max, std::string outfile); //Variable constructor
  virtual ~FiniteFunction(); //Destructor 
  double rangeMin(); //Low end of the range 
  double rangeMax(); //High end of the range
  double integral(int Ndiv = 1000); 

  std::vector< std::pair<double,double> > scanFunction(int Nscan = 1000); //Scan over function to plot it
  void setRangeMin(double RMin);
  void setRangeMax(double RMax);
  void setOutfile(std::string outfile);
  void plotFunction(); //Plot 
  
  //Plot the supplied data points (either provided data or points sampled from function) as a histogram using NBins
  void plotData(std::vector<double> &points, int NBins, bool isdata=true); //NB! use isdata flag to pick between data and sampled distributions
  virtual void printInfo(); //Dump parameter info about the current function (Overridable)
  virtual double callFunction(double x); //Call the function with value x (Overridable)

  //Sample the function (whichever callFunction currently points at) using the Metropolis algorithm.
  //Nsamples: number of points returned, sigma: width of the normal proposal distribution,
  //burnIn: number of initial steps discarded so the chain forgets its random starting point
  std::vector<double> sampleMetropolis(int Nsamples, double sigma, int burnIn = 1000);
  double acceptanceRate(); //Fraction of proposals accepted in the most recent call to sampleMetropolis

  //Protected members can be accessed by child classes but not users
protected:
  double m_RMin;
  double m_RMax;
  double m_Integral;
  int m_IntDiv = 0; //Number of division for performing integral
  std::string m_FunctionName;
  std::string m_OutData; //Output filename for data
  std::string m_OutPng; //Output filename for plot
  std::vector< std::pair<double,double> > m_data; //input data points to plot
  std::vector< std::pair<double,double> > m_samples; //Holder for randomly sampled data 
  std::vector< std::pair<double,double> > m_function_scan; //holder for data from scanFunction 

  bool m_plotfunction = false; //plotting flag
  bool m_plotdatapoints = false; //plotting flag
  bool m_plotsamplepoints = false; //plotting flag
  double m_AcceptanceRate = 0.0; //Acceptance rate of Metropolis
  double integrate(int Ndiv);

  std::vector< std::pair<double, double> > makeHist(std::vector<double> &points, int Nbins); //Helper function to turn data points into histogram with Nbins
  void checkPath(std::string outstring); //Helper function to check paths
  void generatePlot(Gnuplot &gp); 
  
private:
  double invxsquared(double x); //The default functional form
};