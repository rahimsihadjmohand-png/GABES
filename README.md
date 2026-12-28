Copyright © 2026 Rahim Si Hadj Mohand.

# GABES – Graphical \& Accelerated Boundary Element Solver

GABES is an open-source scientific software application developed as part of Rahim Si Hadj Mohand's PhD research at the Laboratory of Green and Mechanical Development (LGMD), National Polytechnic School (ENP), Algiers, Algeria.

It provides a graphical environment for analyzing three-dimensional linear elastostatic problems in homogeneous, isotropic media using the collocation Boundary Element Method (BEM).

The solver combines hierarchical matrices (H-matrices) with Adaptive Cross Approximation (ACA) to reduce the computational and memory costs of conventional dense BEM systems. Its on-the-fly evaluation algorithms compute matrix entries and right-hand-side vectors as needed, avoiding explicit assembly and storage of dense system matrices. Specialized procedures for regular, nearly singular, and singular boundary integrals—including an adaptive integration scheme developed for GABES—support accurate numerical evaluation. Selective nodal discontinuity at sharp geometrical features helps preserve accuracy without the substantial increase in degrees of freedom associated with fully discontinuous discretization. Together, these techniques make it practical to simulate larger 3D models with complex notches and geometrical features on conventional shared-memory workstations.

Designed for 64-bit Windows, GABES supports triangular surface meshes and includes an interactive 3D interface for importing geometry, defining material and numerical parameters, assigning boundary conditions, and running simulations. Integrated post-processing tools visualize and evaluate displacements, stresses, and strains at boundary and interior points, with results available as color maps, deformed configurations, and CSV data for further analysis.

## RELEASE NOTES – GABES v2.0.2

This release introduces a major update to GABES, bringing substantial improvements to the Boundary Element Method (BEM) solver, the underlying H-matrix framework and numerical parameter configuration, third-party dependencies, and project configuration. The main changes include:

1\. Replaced the previous AHMED-based H-matrix implementation with H2Lib;

2\. Replaced Intel oneMKL BLAS with OpenBLAS;

3\. Replaced the vcpkg-based Cairo dependency with cairo-windows;

4\. Improved memory efficiency through compressed H-Matrix representations;

5\. Improved ACA-based H-Matrix compression;

6\. Evaluation of matrix coefficients and right-hand-side vector components on-the-fly, avoiding the assembly and storage of dense system matrices;

7\. Support for H-Matrix-based direct and iterative solvers, including H-LU and GMRES;

8\. Integration of controlled H-LU preconditioning to improve iterative solver performance;

9\. Better configuration for integration, H-Matrix and solver parameters;

10\. Graphical user-interface improvements and refinements;

11\. Bug fixes and corrections to computational errors.

12\. Improved project configuration through centralized MSBuild property files (.props), simplifying the configuration of external library paths.





## 1\. DOWNLOAD AND INSTALLATION

GABES is open-source and available on GitHub:

* [Source code](https://github.com/rahimsihadjmohand-png/GABES)
* [Latest binary release](https://github.com/rahimsihadjmohand-png/GABES/releases/latest)

### 1.1. Downloading the Latest Official Release

Official GABES releases include a Windows installer and a portable release, so users can install and run GABES without compiling the source code.

1. Open the [GABES repository](https://github.com/rahimsihadjmohand-png/GABES).
2. Visit the [GABES Releases page](https://github.com/rahimsihadjmohand-png/GABES/releases) or download the [latest official release](https://github.com/rahimsihadjmohand-png/GABES/releases/latest).
3. Under **Assets**, download either the Windows installer or the portable release ZIP file.
4. If using the installer, follow the Windows installation wizard.
5. If using the portable package, extract the ZIP file to the desired directory. The executable is located in the `bin` directory, from which a desktop shortcut can be created.

Official releases are built with Intel oneMKL. Users of these releases do not need to install oneMKL or OpenBLAS.

> \\\*\\\*About Windows SmartScreen:\\\*\\\* GABES is currently unsigned because a code-signing certificate has not yet been acquired. Consequently, Windows SmartScreen may display a warning when launching the installer or executable. To ensure authenticity, download GABES only from the official GABES repository. If a SmartScreen warning appears, select \\\*\\\*More info\\\*\\\*, then \\\*\\\*Run anyway\\\*\\\*.

Source-code archives for each official release are also available on the release page. Repository updates may occur before a new release is published; users needing the newest source code can obtain it directly from the main repository page.

### 1.2. Downloading the Source Code

To download the GABES source code as a ZIP archive, visit the [GABES repository](https://github.com/rahimsihadjmohand-png/GABES), click **Code**, then select **Download ZIP**. Alternatively, if Git is installed, clone the repository by running:

```bash
git clone https://github.com/rahimsihadjmohand-png/GABES.git
```

After extracting the archive, the main contents include:

* `Examples/` — Sample models for a cantilever beam and a connecting lug, with their geometry and GABES files.
* `GABES/` — GABES C++ source code, resources, and Visual Studio project files.
* `H2Lib/` — H2Lib C source code and Visual Studio project files.
* `doc/` — User Guide and GUI Command Activation Table.
* `Third-party licenses/` — License documents for third-party components.
* `GABES.sln` — The main Visual Studio solution.
* `Dependencies.props.example` — Dependency configuration file template.
* `Directory.Build.props` — Shared MSBuild configuration.
* `.gitattributes` — Git configuration for the repository.
* `LICENSE` — Complete text of the GNU General Public License, version 3.
* `LICENSE-EXCEPTION.txt` — Additional permission for combining GABES with certain proprietary libraries.
* `THIRD-PARTY-NOTICES.txt` — Third-party components and their licenses.
* `README.md` — Project overview and setup information.

### 1.3. Prerequisites

Microsoft Visual Studio is mandatory for compiling the source code. Microsoft provides free editions of Visual Studio, including Visual Studio Community: [Visual Studio downloads](https://visualstudio.microsoft.com/downloads/)

During Visual Studio installation, in **Visual Studio Installer** select the **Desktop development with C++** workload and enable MFC support for C++ (In **Installation Details** panel, under the **Desktop Development with C++** check the MFC component for the installed platform toolset). MFC is not enabled by default, and should be explicitly enabled by the user.

### 1.4. Third-Party Dependencies

* **H2Lib:** Provides the H-matrix framework and related solvers. H2Lib is included in the repository as a separate Visual Studio project and integrated into the GABES solution. Its build output is pre-configured for use by GABES and does not need further user configuration.
* **DirectX 9.0 SDK (June 2010):** Provides functionality for the 3D environment. The SDK is available from [Microsoft](https://www.microsoft.com/en-us/download/details.aspx?id=6812).
* **BLAS and LAPACK:** Provide the linear algebra routines used by H2Lib. The solution is configured for two implementations, and only the one you intend to use is required:

  * [OpenBLAS](https://github.com/OpenMathLib/OpenBLAS/releases/latest): open-source, used by the **Debug**, **Release** and **Static Release** configurations. It is the simplest choice for compiling GABES.
  * [Intel oneMKL](https://www.intel.com/content/www/us/en/developer/tools/oneapi/onemkl.html): proprietary, used by the **MKL Release** and **MKL Static Release** configurations, with which the official releases are built.

  Another compatible implementation may be used after changing the project settings. GABES supports 64-bit builds only and uses the 32-bit integer (LP64) interface of these libraries.

* **Cairo:** Used to draw the H-matrix block partitions. The latest GABES release was built with [cairo-windows](https://github.com/preshing/cairo-windows/releases/latest). Other implementations, such as vcpkg Cairo, may be used, but the Visual Studio configuration and MSBuild paths in `Dependencies.props.example` are set up for cairo-windows. Update those paths if using another implementation.

For details on these dependencies, see Chapter 2 of the [User Guide](https://github.com/rahimsihadjmohand-png/GABES/blob/main/doc/User_Guide.pdf).

### 1.5. Configuring Library Paths

After installing the third-party dependencies, configure their locations in `Dependencies.props`. Copy `Dependencies.props.example` to a new file named `Dependencies.props` and place it in the project root, alongside `GABES.sln`.

Update the following paths in `Dependencies.props` to match your installation locations. If the paths in the example file already match your setup, you can leave them unchanged.

|Path|Library|Required for|
|-|-|-|
|`DIRECTX\\\_DIR`|DirectX SDK (June 2010)|All configurations|
|`CAIRO\\\_DIR`|cairo-windows|All configurations|
|`BLAS\\\_DIR`|OpenBLAS|Debug, Release, Static Release|
|`MKL\\\_DIR`|Intel oneMKL|MKL Release, MKL Static Release|
|`INTEL\\\_OMP\\\_DIR`|Intel OpenMP runtime (in the `compiler` folder of Intel oneAPI)|MKL Release, MKL Static Release|

### 1.6. Code Compilation

To view the code in Visual Studio, open the solution file `GABES.sln`. The provided GABES solution is configured for Visual Studio 2022 and uses the Platform Toolset `v143`. Before building the project with another Visual Studio version, change the Platform Toolset to match the installed toolset. For example, if you are using Visual Studio 2026, change the Platform Toolset to `v145`.

To change it, open **View > Solution Explorer**, right-click the **GABES** project, and select **Properties**. In the Properties dialog, set **Configuration** to **All Configurations**, then select **Configuration Properties > General** and choose the installed toolset from **Platform Toolset**. Repeat these steps for the **H2Lib** project. Using **All Configurations** applies the setting to every configuration listed below.

#### Build Configurations

|Configuration|BLAS and LAPACK|MFC and C/C++ runtime|Intended use|
|-|-|-|-|
|**Debug**|OpenBLAS|DLL|Development and debugging|
|**Release**|OpenBLAS|DLL|General use|
|**Static Release**|OpenBLAS|Static|Portable builds|
|**MKL Release**|Intel oneMKL|DLL|Official installer|
|**MKL Static Release**|Intel oneMKL|Static|Official portable release|

Once the required third-party dependencies have been installed and the paths configured, compile the code to produce a working executable. H2Lib must be built before GABES, **using the same configuration**.

H2Lib generally needs to be compiled only once, as its source code normally does not require modification. Users may, however, modify or further develop the library to explore and adapt the internal implementation of its H-Matrix algorithms. After H2Lib has been built successfully, users can modify or customize the GABES C++ source code and compile their own customized or forked version.

#### Compiling H2Lib

Select the required build configuration from the Visual Studio toolbar. In Solution Explorer, right-click the H2Lib project and select **Build**. Repeat this for each configuration you intend to use.

Alternatively, right-click H2Lib and select **Set as Startup Project**, then build the selected configuration using the **Build** command or toolbar button. Setting H2Lib as the Startup Project is not required for compilation, but may be useful when debugging the library.

#### Compiling GABES

After H2Lib has been built, build the GABES project in the same configuration. Right-click GABES in Solution Explorer and select **Build**. The executable is created in `bin/GABES/<configuration>/`, together with the BLAS or OpenMP and Cairo DLLs copied by the build.

To run GABES from Visual Studio, set it as the Startup Project and select **Debug > Start Debugging** (F5). In Debug configuration, the debugger loads debugging symbols and monitors execution. It stops at breakpoints or runtime errors, helping developers trace execution, diagnose issues, and fix bugs.

> \\\*\\\*Note:\\\*\\\* Debug builds include symbols that facilitate development and debugging, but produce larger and generally slower executables. The performance drop can be particularly significant for a scientific computing application such as GABES. Use one of the Release configurations for the final executable intended for deployment. 

#### Static Release Configurations

The **Static Release** and **MKL Static Release** configurations link the Microsoft Foundation Classes (MFC) and the C/C++ runtime libraries statically, reducing the need for separately installed Microsoft runtime DLLs. Build both H2Lib and GABES using the same configuration to ensure consistent runtime-library settings.

Static linking does not remove every DLL dependency. Cairo and D3DX9 (`D3DX9\\\_43.dll`) are still loaded dynamically, as is OpenBLAS in **Static Release**. The OpenMP runtime also remains a DLL: `vcomp140.dll` (Microsoft) with OpenBLAS, or `libiomp5md.dll` (Intel) with oneMKL.

#### Intel oneMKL Configurations

In **MKL Release** and **MKL Static Release**, oneMKL itself is linked statically, so no `mkl\\\_\\\*.dll` file is required at run time. The libraries are listed explicitly in the project settings. Leave the **Use oneMKL** property of the Intel Visual Studio integration set to **No**, and do not enable the 64-bit integer (ILP64) interface.

These configurations use the Intel OpenMP runtime instead of the Microsoft one, so `vcomp.lib` is excluded in the linker settings. Loading both runtimes in the same program should be avoided.

## 2\. FURTHER INFORMATION

For detailed information concerning:

1\. Software installation and configuration;

2\. Theoretical background and numerical formulations;

3\. Software architecture and organization;

4\. Detailed descriptions of the graphical interface and its functionalities;

5\. Step-by-step tutorials and demonstration examples;

please refer to the [User's Guide](https://github.com/rahimsihadjmohand-png/GABES/blob/main/doc/User_Guide.pdf).

## 3\. LICENSE

GABES is distributed under the GNU General Public License, version 3 (GPL-3.0), with an additional permission under section 7 of that license.

* [LICENSE](LICENSE): complete text of the GPL-3.0.
* [LICENSE-EXCEPTION.txt](LICENSE-EXCEPTION.txt): additional permission for combining GABES with certain proprietary libraries.
* [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt): third-party components and their licenses.

GABES includes a modified version of [H2Lib](https://github.com/H2Lib/H2Lib), distributed under the GNU Lesser General Public License, version 3. The changes are listed in [H2Lib/MODIFICATIONS.txt](H2Lib/MODIFICATIONS.txt).

## 4\. ACKNOWLEDGEMENTS

The support provided by the Directorate-General for Scientific Research and Technological Development (DG-RSDT) of the Algerian government through a research grant is gratefully acknowledged. The Laboratory of Green and Mechanical Development (LGMD) at the National Polytechnic School (ENP) is also gratefully acknowledged for providing the resources and research environment that contributed to the development of GABES.

The guidance and support provided by Pr. Yacine Belkacemi and Pr. Said Rechak (PhD supervisors) are gratefully acknowledged. Their scientific guidance, technical advice, constructive discussions, and valuable recommendations throughout this research are sincerely appreciated.

## 5\. FEEDBACK AND CONTRIBUTIONS

Feedback from users and researchers is highly appreciated. Comments, constructive feedback, and critical suggestions regarding the software, its numerical methods, performance, and usability are warmly welcomed. Such contributions are valuable for identifying limitations, improving existing features, and guiding the future development of GABES.

Readers are encouraged to share their observations, report issues, and propose improvements through the project's GitHub repository or by contacting the author directly

**author:** Rahim Si Hadj Mohand

**email:** rahim.si\_hadj\_mohand@g.enp.edu.dz

**Laboratory:** Laboratory of Green and Mechanical Development (LGMD)

**Institution:** National Polytechnic School (ENP)

**Address:** 10, Rue des Frères Oudek, Hassen Badi, El Harrach, 16200, Algiers, Algeria.

