
// Usage: ./TestFiniteFunctions [path/to/MysteryDataXXXXX.txt]


#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>
#include "FiniteFunctions.h"

//Read one number per line
std::vector<double> readData(const std::string &filename){
  std::vector<double> data;
  std::ifstream file(filename);
  if (!file){
    std::cout << "Could not open " << filename << std::endl;
    return data;
  }

  double value;
  while (file >> value) data.push_back(value); //skip anything that isnt a number
  return data;
}

//Find the first MysteryData*.txt in Outputs/data
std::string findMysteryFile(){
  const std::string dir = "Outputs/data";
  if (!std::filesystem::exists(dir)) return "";
  for (const auto &entry : std::filesystem::directory_iterator(dir)){
    std::string name = entry.path().filename().string();
    if (name.rfind("MysteryData", 0) == 0 && entry.path().extension() == ".txt")
      return entry.path().string();
  }
  return "";
}


int main(int argc, char **argv){
  std::string filename = (argc > 1) ? argv[1] : findMysteryFile();
  if (filename.empty()){
    std::cout << "No data file given and none found in Outputs/data. Run ./GenerateRandomData first." << std::endl;
    return 1;
  }

  std::vector<double> data = readData(filename);
  if (data.empty()){
    std::cout << "No data read from " << filename << std::endl;
    return 1;
  }
  std::cout << "Read " << data.size() << " points from " << filename << std::endl;

  //Plot over the range of the data
  double dataMin = *std::min_element(data.begin(), data.end());
  double dataMax = *std::max_element(data.begin(), data.end());
  std::cout << "Data range: " << dataMin << " to " << dataMax << std::endl;

  FiniteFunction func(dataMin, dataMax, "DefaultFunction");
  func.integral(100000); //Should be atan(max) - atan(min) once the integrator works
  func.printInfo();
  func.plotFunction();
  func.plotData(data, 100, true);

  // Sample from the function using the Metropolis algorithm
  int Nsamples = 10000;
  double sigma = 1.5;   // adujstable
  int burnIn = 1000;

  std::vector<double> samples = func.sampleMetropolis(Nsamples, sigma, burnIn);
  std::cout << "Acceptance rate (sigma = " << sigma << "): " << func.acceptanceRate() << std::endl;
  func.plotData(samples, 100, false); // false = blue

  return 0; // Plot is written when func is destroyed

  
}