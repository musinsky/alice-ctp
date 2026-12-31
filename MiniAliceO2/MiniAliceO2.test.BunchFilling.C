// 2026-11-29
// https://github.com/AliceO2Group/AliceO2/blob/dev/macro/CreateBCPattern.C
// https://github.com/AliceO2Group/AliceO2/blob/dev/macro/CreateGRPLHCIFObject.C
//
// https://alice-talk.web.cern.ch/t/access-to-lhc-filling-scheme/1073

// root [0] .x MiniAliceO2.test.BunchFilling.C
// root [1] .L MiniAliceO2.test.BunchFilling.C++
// root [2] MiniAliceO2_test_BunchFilling()
//
// root [0] gSystem->AddIncludePath("-I build/include/")
// root [1] gSystem->Load("build/libMiniAliceO2.so")
// root [2] .L MiniAliceO2.test.BunchFilling.C++
// root [3] MiniAliceO2_test_BunchFilling()

#ifdef __CLING__
printf("__CLING__\n\n");
// clang-format off
R__ADD_INCLUDE_PATH(build/include/)      // not real needed
R__LOAD_LIBRARY(build/libMiniAliceO2.so) // libMiniAliceO2.so also contains headers
// clang-format on
#endif

#include <TFile.h>

#include <iostream>

#include "DataFormatsParameters/GRPLHCIFData.h"

void MiniAliceO2_test_BunchFilling()
{
  o2::parameters::GRPLHCIFData test;
  test.setFillNumberWithTime(0, 11822);
  test.setInjectionSchemeWithTime(0, "50ns_1240b_1032_1032_557_56bpi_PbPb");
  test.setCrossingAngleWithTime(0, 123.456);
  o2::BunchFilling testBunch;
  testBunch.setBC(12);
  testBunch.setBC(15);
  testBunch.setBC(75);
  test.setBunchFillingWithTime(0, testBunch);

  TFile outf("MiniAliceO2.test.BunchFilling.root?reproducible", "RECREATE");
  // outf.WriteObjectAny(&test, "o2::parameters::GRPLHCIFData", "ccdb_object");
  // outf.WriteObjectAny(&test, TClass::GetClass<o2::parameters::GRPLHCIFData>(), "ccdb_object");
  outf.WriteObject(&test, "ccdb_object");
  outf.Close();
  std::cout << "File: '" << outf.GetName() << "' recreated\n" << std::endl;

  TFile inf("MiniAliceO2.test.BunchFilling.root", "READ");
  o2::parameters::GRPLHCIFData* pTest = nullptr;
  pTest = inf.Get<o2::parameters::GRPLHCIFData>("ccdb_object");
  if (pTest) {
    std::cout << "Fill Number: " << pTest->getFillNumber() << std::endl;
    std::cout << "Injection scheme: " << pTest->getInjectionScheme() << std::endl;
    std::cout << "Crossing Angle: " << pTest->getCrossingAngle() << std::endl;
    std::cout << "Number of I bunches: " << pTest->getBunchFilling().getNBunches(-1) << std::endl;
    pTest->getBunchFilling().print(-1);
  }
  inf.Close();
}
