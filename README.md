
A GEANT4 simulation of the H-Line vault at iThemba LABS, composed of the AFRODITE array of LaBr3 detectors

This package can be used for realistic simulation of typical experimental setups. This can be useful
to determine important information about the setup such as the gamma energy response, etc.

Currently this package implements the following:
- CLOVER HPGe detectors (Eurogam type), manufactured by Canberra.
- Large volume LaBr3:Ce detectors (3.5x8")
- Fast timing LaBr3:Ce detectors (2x2")
- The full AFRODITE frame, will be changed to the half frame

## Installation

### Dependencies
This packages depends on the following packages:
- `Geant4`, for installation see [here](https://geant4-userdoc.web.cern.ch/UsersGuides/InstallationGuide/html/index.html)
- `happly`, header-only `.ply` parser, vendored in the build tree (no need for manual install)

### Build
1) Clone this project
    ```
    git clone https://github.com/jeppekth/AFRODITE-HLine
    ```
2) Configure lib using CMake
    ```
   cd AFRODITE-HLine
   ./build.sh 0 // use 1 for DEBUG build type
   ```
6) Run
    ```
   ./app/build/AFRODITE
   ```
   
## Limitation
Currently the setup hasn't 
