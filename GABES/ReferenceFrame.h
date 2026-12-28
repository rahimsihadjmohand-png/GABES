// GABES: Graphical & Accelerated Boundary Element Solver
// Copyright (C) 2026 Rahim Si Hadj Mohand
//
// This file is part of GABES.
//
// GABES is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, version 3 of the License.
//
// GABES is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with GABES. If not, see <https://www.gnu.org/licenses/>.
//
// SPDX-License-Identifier: GPL-3.0-only





#pragma once
#include "Model.h"


namespace BEM_3D
{
	class ReferenceFrame
	{
	public:
		ReferenceFrame();
		ReferenceFrame(CString strName);

		void ToGlobalCoord(Vertex& V_local)const;
		void ToLocalCoord(Vertex& V_Global)const;

		void ToCylindricalCoord(const Vertex& V_local, double& R, double& Theta, double& Z_)const;
		void ToSphericalCoord(const Vertex& V_local, double& R, double& Theta, double& Phi)const;

		static void LoadGizmo(IDirect3DDevice9* pD3ddev);

		void Draw()const;
		bool IsValid() const;

		void SetCoordinateRanges(const Model& rModel);

		void Serialize(CArchive& ar);

	public:
		Vertex m_Origin;  // The coordinate of the origine
		Vector m_Vx;      // The unitary vector of the X axis
		Vector m_Vy;      // The unitary vector of the Y axis
		Vector m_Vz;      // The unitary vector of the Z axis

		// Cartesian Range
		double m_X_min;
		double m_X_max;
		double m_Y_min;
		double m_Y_max;
		double m_Z_min;
		double m_Z_max;

		// Cylindrincal Range
		double m_Rc_min;
		double m_Rc_max;
		
		// Spherical Range
		double m_Rs_min;
		double m_Rs_max;


		// Mathematically speaking we only need 6 variables to define a new frame in 3D Euclidian space
		// 3 coordinates of the origin and 3 Euler angles. However to facilitate the Frame definition
		// in the user's perspective we will define the frame using its 3 unitary orthogonal vectors!!
		// and We will force them to be an orthogonal direct triad!!

		CString m_strName;
		bool m_bSelected;
		bool m_bVisible;
		static UINT m_nRefFrameIdx;

	public:
		// Make the mesh data static
		static IDirect3DDevice9* m_pD3ddev;
		static ID3DXMesh* m_pMeshXAxis;
		static ID3DXMesh* m_pMeshYAxis;
		static ID3DXMesh* m_pMeshZAxis;
	};

};


