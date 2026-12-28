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


// CGizmoWnd
#define ID_GIZMO_WND 23012026

class CGizmoWnd : public CWnd
{
	DECLARE_DYNAMIC(CGizmoWnd)

public:
	CGizmoWnd();
	virtual ~CGizmoWnd();

	BOOL CreateGizmoWnd(CWnd* pParent);
	void RenderFrame(float XRotAng, float YRotAng);
	void InitializeD3D();

	void SetWndSize(int Width, int Height) 
	{
		m_Width = Width;
		m_Height = Height;
	}


private:
	void CleanUpD3D();
	void SetGeometryPipeline(float XRotAng, float YRotAng);
	IDirect3DDevice9* m_pD3ddev;
	ID3DXMesh* m_pMeshXAxis;
	ID3DXMesh* m_pMeshYAxis;
	ID3DXMesh* m_pMeshZAxis;
	const float m_Z;
	int m_Width;
	int m_Height;

protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


