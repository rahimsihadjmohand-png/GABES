Copyright © 2026 Rahim Si Hadj Mohand.

# GABES – Graphical \& Accelerated Boundary Element Solver

GABES is an open-source scientific software application developed as part of Rahim Si Hadj Mohand's PhD research at the Laboratory of Green and Mechanical Development (LGMD), National Polytechnic School (ENP), Algiers, Algeria.

It provides a graphical environment for analyzing three-dimensional linear elastostatic problems in homogeneous, isotropic media using the collocation Boundary Element Method (BEM).

The solver combines hierarchical matrices (H-matrices) with Adaptive Cross Approximation (ACA) to reduce the computational and memory costs of conventional dense BEM systems. Its on-the-fly evaluation algorithms compute matrix entries and right-hand-side vectors as needed, avoiding explicit assembly and storage of dense system matrices. Specialized procedures for regular, nearly singular, and singular boundary integrals—including an adaptive integration scheme developed for GABES—support accurate numerical evaluation. Selective nodal discontinuity at sharp geometrical features helps preserve accuracy without the substantial increase in degrees of freedom associated with fully discontinuous discretization. Together, these techniques make it practical to simulate larger 3D models with complex notches and geometrical features on conventional shared-memory workstations.

Designed for 64-bit Windows, GABES supports triangular surface meshes and includes an interactive 3D interface for importing geometry, defining material and numerical parameters, assigning boundary conditions, and running simulations. Integrated post-processing tools visualize and evaluate displacements, stresses, and strains at boundary and interior points, with results available as color maps, deformed configurations, and CSV data for further analysis.

## RELEASE NOTES – GABES v2.0.1

This release introduces a major update to GABES, featuring substantial improvements to the Boundary Element Method (BEM) solver and its underlying H-Matrix framework.

The main changes include:

a. Replacement of the previous AHMED-based H-Matrix implementation with H2Lib;

b. Improved memory efficiency through compressed H-Matrix representations and on-request evaluation of BEM matrix entries, avoiding the assembly and storage of dense system matrices;

c. Improvements to ACA-based H-Matrix compression;

d. Support for H-Matrix-based direct and iterative solvers, including H-LU and GMRES;

e. Integration of H-LU-based preconditioning to improve iterative solver performance;

f. Improved configuration options for numerical integration, H-Matrix construction, and solver parameters;

g. Graphical user interface improvements and refinements;

h. Bug fixes and corrections to numerical and computational issues.

This version represents a substantial architectural and performance evolution of GABES while preserving its graphical workflow for three-dimensional elastostatic analysis.

## 1\. DOWNLOAD AND INSTALLATION

GABES is open-source and available on GitHub:

* [Source code](https://github.com/rahimsihadjmohand-png/GABES)
* [Latest binary release](https://github.com/rahimsihadjmohand-png/GABES/releases/latest)

### 1.1. Downloading the Latest Official Release

Official GABES releases include a Windows installer, so users can install and run GABES without compiling the source code.

1. Open the [GABES repository](https://github.com/rahimsihadjmohand-png/GABES).
2. Visit the [GABES Releases page](https://github.com/rahimsihadjmohand-png/GABES/releases) or download the [latest official release](https://github.com/rahimsihadjmohand-png/GABES/releases/latest).
3. In the **Assets** section, download the Windows installer.
4. Run the installer and follow the Windows installation wizard.

> \\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\*About Windows SmartScreen:\\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\* GABES is currently unsigned because a code-signing certificate has not yet been acquired. This is a packaging limitation. To ensure authenticity, download GABES only from the official \\\\\\\\\\\\\\\[GABES repository](https://github.com/rahimsihadjmohand-png/GABES), \\\\\\\\\\\\\\\[Releases page](https://github.com/rahimsihadjmohand-png/GABES/releases), or \\\\\\\\\\\\\\\[latest release](https://github.com/rahimsihadjmohand-png/GABES/releases/latest). If Windows Defender SmartScreen displays a warning, select \\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\*More info\\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\*, then \\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\*Run anyway\\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\* only after confirming that the installer came from the official GABES repository.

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
* `doc/` — The User Guide. and GUI Command Activation Table.
* `GABES.sln` — The main Visual Studio solution.
* `Dependencies.props.example` — Dependency configuration file template.
* `Directory.Build.props` — Shared MSBuild configuration.
* `.gitattributes` — Git configuration for the repository.
* `LICENSE` — License terms.
* `README.md` — Project overview and setup information.

### 1.3. Prerequisites

Microsoft Visual Studio is mandatory for compiling the source code. Microsoft provides free editions of Visual Studio, including Visual Studio Community: [Visual Studio downloads](https://visualstudio.microsoft.com/downloads/)

During Visual Studio installation, in **Visual Studio Installer** select the **Desktop development with C++** workload and enable MFC support for C++ (In **Installation Details** panel, under the **Desktop Development with C++** check the MFC component for the installed platform toolset). MFC is not enabled by default, and should be explicitly enabled by the user.

### 1.4. Third-Party Dependencies

* **H2Lib:** Provides the H-matrix framework and related solvers. H2Lib is included in the repository as a separate Visual Studio project and integrated into the GABES solution. Its build output is pre-configured for use by GABES and does not need further user configuration.
* **DirectX 9.0 SDK (June 2010):** Provides functionality for the 3D environment. The SDK is available from [Microsoft](https://www.microsoft.com/en-us/download/details.aspx?id=6812).
* **BLAS:** The latest GABES release was built with [OpenBLAS](https://github.com/OpenMathLib/OpenBLAS/releases/latest). Other BLAS implementations, such as Intel oneMKL, may be used, but the Visual Studio configuration and MSBuild paths in `Dependencies.props.example` are set up for OpenBLAS. Update those paths if using another implementation. GABES supports 64-bit builds only.
* **Cairo:** Used to draw the H-matrix block partitions. The latest GABES release was built with [cairo-windows](https://github.com/preshing/cairo-windows/releases/latest). Other implementations, such as vcpkg Cairo, may be used, but the Visual Studio configuration and MSBuild paths in `Dependencies.props.example` are set up for cairo-windows. Update those paths if using another implementation.

For details on these dependencies, see Chapter 2 of the [User Guide](https://github.com/rahimsihadjmohand-png/GABES/blob/main/doc/User_Guide.pdf).

### 1.5. Configuring Library Paths

After installing the third-party dependencies, configure their locations in `Dependencies.props`. Copy `Dependencies.props.example` to a new file named `Dependencies.props` and place it in the project root, alongside `GABES.sln`.

Update the `DIRECTX\\\\\\\\\\\\\\\_DIR`, `BLAS\\\\\\\\\\\\\\\_DIR`, and `CAIRO\\\\\\\\\\\\\\\_DIR` paths in `Dependencies.props` to match your installation locations. If the paths in the example file already match your setup, you can leave them unchanged.

### 1.6. Code Compilation

To view the code in Visual Studio, open the solution file `GABES.sln`. The provided GABES solution is configured for Visual Studio 2022 and uses the Platform Toolset `v143`. Before building the project with another Visual Studio version, change the Platform Toolset to match the installed toolset version. For example, if you are using Visual Studio 2026, change the Platform Toolset to `v145`.

To change it, open **View > Solution Explorer**, right-click the **GABES** project, and select **Properties**. In the Properties dialog, set **Configuration** to **All Configurations** and **Platform** to **x64**, then select **Configuration Properties > General** and choose the installed toolset from **Platform Toolset**. Repeat these steps for the **H2Lib** project. Using **All Configurations** applies the setting to both Debug and Release.

Once all third-party dependencies have been installed and the project parameters configured, compile the code to produce a working executable. Before compiling GABES, first build the H2Lib library project in both Debug and Release configurations.

H2Lib generally needs to be compiled only once, as its source code normally does not require modification. Users may, however, modify or further develop the library to explore and adapt the internal implementation of its H-Matrix algorithms. After H2Lib has been built successfully, users can modify or customize the GABES C++ source code and compile their own customized or forked version.

#### Compiling H2Lib

Select the required build configuration (Debug or Release) from the Visual Studio toolbar. In Solution Explorer, right-click the H2Lib project and select **Build**. Repeat this for both configurations.

Alternatively, right-click H2Lib and select **Set as Startup Project**, then build the selected configuration using the **Build** command or toolbar button. Setting H2Lib as the Startup Project is not required for compilation, but may be useful when debugging the library.

#### Compiling GABES

After H2Lib has been built in both Debug and Release configurations, build the GABES project. Right-click GABES in Solution Explorer and select **Build**, or set GABES as the Startup Project and use the Visual Studio toolbar's **Build** button.

When compilation completes successfully, Visual Studio launches the application. In Debug configuration, the debugger loads debugging symbols and monitors execution. It stops at breakpoints or runtime errors, helping developers trace execution, diagnose issues, and fix bugs.

> \\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\*Note:\\\\\\\\\\\\\\\*\\\\\\\\\\\\\\\* Debug builds include symbols that facilitate development and debugging, but produce larger and generally slower executables. This can be particularly significant for scientific computing applications such as GABES. Use the Release configuration for the final executable intended for deployment. The official release, for example, was built using the Release configuration.

#### Static Release Configuration

The solution also provides a **Static Release** configuration. This configuration links the Microsoft Foundation Classes (MFC) and the C/C++ runtime libraries statically, reducing the need for separately installed Microsoft runtime DLLs. Build both H2Lib and GABES using this configuration to ensure consistent runtime-library settings. Static linking does not remove every DLL dependency: third-party libraries and system components, such as OpenBLAS, Cairo, and DirectX, may still be loaded dynamically. Nevertheless, Static Release reduces external runtime requirements and can simplify the preparation of portable GABES releases.



## 2\. FURTHER INFORMATION

For detailed information concerning:

1\. Software installation and configuration;

2\. Theoretical background and numerical formulations;

3\. Software architecture and organization;

4\. Detailed descriptions of the graphical interface and its functionalities;

5\. Step-by-step tutorials and demonstration examples;

please refer to the [User's Guide](https://github.com/rahimsihadjmohand-png/GABES/blob/main/doc/User_Guide.pdf).

## 3\. LICENSE

GABES is distributed under the GNU General Public License, version 3 (GPL-3.0).

The complete license text is provided in the [LICENSE](https://github.com/rahimsihadjmohand-png/GABES/blob/main/LICENSE) file.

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

