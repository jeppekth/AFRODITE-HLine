//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//      ----------------------------------------------------------------
//                          AFRODITE (iThemba Labs)
//      ----------------------------------------------------------------
//
//      Github repository: https://www.github.com/KevinCWLi/AFRODITE
//
//      Main Author:    K.C.W. Li
//
//      email: likevincw@gmail.com
//

#include "user/DetectorConstruction.hh"

#include <G4NistManager.hh>
#include <G4Box.hh>
#include <G4Sphere.hh>
#include <G4LogicalVolume.hh>
#include <G4RotationMatrix.hh>
#include <G4Transform3D.hh>
#include <G4Trd.hh>
#include <G4AssemblyVolume.hh>

#include <G4Material.hh>
#include <G4MaterialPropertiesTable.hh>
#include <G4Tubs.hh>
#include <G4PVPlacement.hh>
#include <G4SDManager.hh>
#include <G4GeometryTolerance.hh>

#include <G4UserLimits.hh>
#include <G4VisAttributes.hh>
#include <G4Colour.hh>
#include <G4SystemOfUnits.hh>
#include <G4String.hh>
#include <globals.hh>


#include <G4PhysicalVolumeStore.hh>
#include <G4SolidStore.hh>


#include <G4MagneticField.hh>
#include <G4FieldManager.hh>
#include <G4TransportationManager.hh>

#include "detector/CloverFactory.hh"
#include "detector/OCLLaBr3.hh"
#include "detector/FTALaBr3.hh"
#include "detector/S2Factory.hh"

#include "DetectorSetupMessenger.hh"
#include "Frame/DetectorFrame.hh"

#include <meshreader/MeshReader.hh>

// Generated at build time by bin2cpp (see cmake/EmbedBinary.cmake) from the
// corresponding .ply files under Mesh-Models/.
//#include "TargetChamber.mesh.hh"
#include "DetectorFrame.mesh.hh"

#include <cmath>
#include <memory>
#include <fstream>
#include <string>

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::DetectorConstruction()
    : G4VUserDetectorConstruction()
    , fCheckOverlaps( false )
    , WorldSize( 5. * m )
    , fMessenger( new DetectorSetupMessenger( fFrame ) )
{
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::~DetectorConstruction()
{
    delete fMessenger;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{    
    // Define volumes
    return DefineVolumes();
}


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::DefineVolumes()
{

    //////////////////////////////////////
    //          Get Materials           //
    //////////////////////////////////////
    
    ////    NIST Defined Elemental Material
    G4Material* G4_Al_Material  = G4NistManager::Instance()->FindOrBuildMaterial("G4_Al");

    ////    NIST Defined Materials and Compounds
    G4Material* G4_Galactic_Material = G4NistManager::Instance()->FindOrBuildMaterial("G4_Galactic");
    G4Material* G4_Air_Material = G4NistManager::Instance()->FindOrBuildMaterial("G4_AIR");
    G4Material* G4_LITHIUM_CARBONATE_Material = G4NistManager::Instance()->FindOrBuildMaterial("G4_LITHIUM_CARBONATE");
    G4Material* G4_concrete_Material = G4NistManager::Instance()->FindOrBuildMaterial("G4_CONCRETE");

    // Detector factories are created lazily below, only for the detector types
    // that actually occupy a frame slot.

    G4ThreeVector offset_MathisTC = G4ThreeVector(0*cm, 0*cm, 0*cm);
    //MeshReader targetChamber({TargetChamber_data, TargetChamber_size}, "TargetChamber", offset_MathisTC);
    MeshReader frameMesh({DetectorFrame_data, DetectorFrame_size}, "DetectorFrame", offset_MathisTC);
    
    
    //////////////////////////////////////////////////////////
    //                      WORLD                           //
    //////////////////////////////////////////////////////////
    
    G4Box* SolidWorld = new G4Box("World", (5*m + 50*cm)/2, 200*cm/2., (5*m + 50*cm)/2);
    
    G4LogicalVolume*
    LogicWorld = new G4LogicalVolume(SolidWorld,                //its solid
                                     G4_Galactic_Material,      //its material
                                     "World");                  //its name
    G4VPhysicalVolume*
    PhysiWorld = new G4PVPlacement(0,                        //no rotation
                                   G4ThreeVector(),          //at (0,0,0)
                                   LogicWorld,               //its logical volume
                                   "World",                  //its name
                                   0,                        //its mother  volume
                                   false,                    //no boolean operation
                                   0);                       //copy number


    //////////////////////////////////////////////////////////
    //          Vaccum inside the concrete (air actually)
    //////////////////////////////////////////////////////////

    G4Box* air_solid = new G4Box("Air", (5*m)/2, 150*cm/2., (5*m)/2);
    G4LogicalVolume* LogicVacuumChamber = new G4LogicalVolume(air_solid, G4_Air_Material,"VacuumChamber");


    //////////////////////////////////////////////////////////
    //              Detector frame
    //////////////////////////////////////////////////////////

    if(fFrame.place_frame)
    {
        G4VSolid * SolidFrame = frameMesh.GetSolid();

        G4LogicalVolume* LogicFrame = new G4LogicalVolume(SolidFrame, G4_Al_Material, "FRAME_logic", 0, 0, 0);
        G4RotationMatrix *rot = new G4RotationMatrix();
        //rot->rotateY(180*deg);
        new G4PVPlacement(rot,               // no rotation
                          G4ThreeVector(), // at (x,y,z)
                          LogicFrame,       // its logical volume
                          "FRAME_phys",       // its name
                          LogicVacuumChamber,         // its mother  volume
                          false,           // no boolean operations
                          0,               // copy number
                          fCheckOverlaps); // checking overlaps


        //  Visualisation
        G4VisAttributes* AFRODITE_Frame_VisAtt = new G4VisAttributes(G4Colour(0.8,0.8,0.8));
        AFRODITE_Frame_VisAtt->SetForceSolid(true);
        LogicFrame->SetVisAttributes(AFRODITE_Frame_VisAtt);
    }
    
    
    ////////////////////////////////////////////////////
    //               FRAME SLOT DETECTORS             //
    ////////////////////////////////////////////////////
    //
    // Every frame-mounted detector is placed from its slot. The slot direction
    // (theta, phi) is fixed by the frame; the occupant type and distance come
    // from the runtime configuration (see DetectorSetupMessenger). Factories are
    // built lazily, only for the detector types that are actually used.

    std::unique_ptr<OCLLaBr3>      oclFactory;
    std::unique_ptr<FTALaBr3>      ftaFactory;

    auto placeSlot = [&](const Slot &slot, int copy_no)
    {
        if ( !slot.occupied() )
            return;

        // The detector centre lies along the (fixed) slot direction.
        // (non-const: G4AssemblyVolume::MakeImprint takes it by reference)
        G4ThreeVector position = slot.distance * G4ThreeVector(
                std::sin(slot.theta) * std::cos(slot.phi),
                std::sin(slot.theta) * std::sin(slot.phi),
                std::cos(slot.theta));

        G4RotationMatrix rotm;
        G4AssemblyVolume *assembly = nullptr;

        switch ( slot.type )
        {
            case Detector::Type::ocl_labr:
            {
                rotm.rotateY(slot.theta);
                rotm.rotateZ(slot.phi);
                if ( !oclFactory )
                    oclFactory = std::make_unique<OCLLaBr3>(false);
                assembly = oclFactory->GetAssembly(copy_no, fCheckOverlaps);
                break;
            }
            case Detector::Type::fta_labr:
            {
                // The FTA orientation is historically expressed with the polar
                // axis along +y; recover those native angles from the slot
                // direction so the detector is oriented as it always has been.
                const double theta_n = std::acos(std::sin(slot.theta) * std::sin(slot.phi));
                const double phi_n = std::atan2(std::cos(slot.theta),
                                                -std::sin(slot.theta) * std::cos(slot.phi));
                rotm.rotateX(270.*deg);
                rotm.rotateZ(theta_n);
                rotm.rotateY(phi_n);
                if ( !ftaFactory )
                    ftaFactory = std::make_unique<FTALaBr3>();
                assembly = ftaFactory->GetAssembly(copy_no, fCheckOverlaps);
                break;
            }
            default:
                return;
        }

   
        assembly->MakeImprint(LogicVacuumChamber, position, &rotm, copy_no);
        if ( fCheckOverlaps ){
            auto nVolumes = assembly->TotalImprintedVolumes();
            for ( auto vol = assembly->GetVolumesIterator() ;
                    vol < assembly->GetVolumesIterator() + nVolumes ; ++vol){
                (*vol)->CheckOverlaps();
            }
        }
        
    };

    for ( int i = 0 ; i < DetectorFrame::num_large ; ++i )
        placeSlot(fFrame.large(i), i);
    for ( int i = 0 ; i < DetectorFrame::num_small ; ++i )
        placeSlot(fFrame.small(i), i);
    
    
    //////////////////////////////////////////////////////////
    //                      VISUALISATION
    //////////////////////////////////////////////////////////
    
    G4VisAttributes* World_VisAtt= new G4VisAttributes(G4Colour(0., 0., 0.));
    World_VisAtt->SetVisibility(true);
    LogicWorld->SetVisAttributes(World_VisAtt);
      
    ////////////////////////////
    //  Vacuum Chamber
    
    G4VisAttributes* VacuumChamber_VisAtt= new G4VisAttributes(G4Colour(1.0, 1.0, 1.0));
    //VacuumChamber_VisAtt->SetVisibility(false);
    LogicVacuumChamber->SetVisAttributes(VacuumChamber_VisAtt);

    //
    //always return the physical World
    //
    return PhysiWorld;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
