//
// Created by Vetle Wegner Ingeberg on 19/03/2021.
//

#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <G4Types.hh>
#include <G4RotationMatrix.hh>
#include <G4Transform3D.hh>
#include <G4ThreeVector.hh>

//////////////////////////////////////////////////////////
///                 DETECTOR ARRAY SETUP               ///
//////////////////////////////////////////////////////////

///////////////     CLOVER DETECTORS     ///////////////////
constexpr G4int     numberOf_CLOVER = 8;
constexpr G4int     numberOf_CLOVER_Crystals = 4;
constexpr G4int     numberOf_CLOVER_Shields = numberOf_CLOVER;
constexpr G4int     numberOf_BGO_Crystals = 16;

///////////////     OCL LaBr3            ///////////////////
constexpr G4int     numberOf_OCLLaBr3 = 12;

///////////////     FTA LaBr3            ///////////////////
constexpr G4int     numberOf_FTALaBr3 = 6;

constexpr G4double  ring_constant = 0.5*23.06/0.491;


//////////////////////////////////////////////////////////////////////////
//                          OPERATION MODES
//////////////////////////////////////////////////////////////////////////


///////////////     OCL LaBr3 Detectors - PIXIE16 Sampling     ///////////////////
const G4double      OCLLABR_SamplingTime = 10; // ns
const G4int         OCLLABR_TotalTimeSamples = 10; //
const G4double      OCLLABR_TotalSampledTime = OCLLABR_SamplingTime * OCLLABR_TotalTimeSamples; // ns

///////////////     LaBr3 Detectors - PIXIE16 Sampling     ///////////////////
const G4double      FTALABR_SamplingTime = 10; // ns
const G4int         FTALABR_TotalTimeSamples = 10; //
const G4double      FTALABR_TotalSampledTime = FTALABR_SamplingTime * FTALABR_TotalTimeSamples; // ns





#endif // CONSTANTS_H
