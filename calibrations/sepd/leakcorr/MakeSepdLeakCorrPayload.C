// Writes the CDB payload for the sEPD light-leak correction applied by EpdReco (set_leak_correction(true)).
// Domain SEPD_LEAKCORR, single values:
//   sepd_leak_kring  fraction of a tile's signal seen by each in-sector ring neighbor
//   sepd_leak_kphi   fraction seen by the other tile of the same ring in the sector
// Default values from the O+O 2025 sEPD crosstalk study (MIP scale flat within about 3% up to occupancy 300).
// Usage: root -l -b -q 'MakeSepdLeakCorrPayload.C("SEPD_LEAKCORR_v1.root", 0.030, 0.010)'
#include <cdbobjects/CDBTTree.h>

#include <iostream>
#include <string>

R__LOAD_LIBRARY(libcdbobjects.so)

void MakeSepdLeakCorrPayload(const std::string &outfile = "SEPD_LEAKCORR.root", float kring = 0.030, float kphi = 0.010)
{
  CDBTTree cdbttree(outfile);
  cdbttree.SetSingleFloatValue("sepd_leak_kring", kring);
  cdbttree.SetSingleFloatValue("sepd_leak_kphi", kphi);
  cdbttree.CommitSingle();
  cdbttree.WriteCDBTTree();
  std::cout << "MakeSepdLeakCorrPayload wrote " << outfile << " k_ring " << kring << " k_phi " << kphi << std::endl;
}
