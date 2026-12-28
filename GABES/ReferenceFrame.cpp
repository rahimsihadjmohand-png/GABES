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




#include "pch.h"
#include "resource.h"
#include "ReferenceFrame.h"


using namespace BEM_3D;

IDirect3DDevice9* ReferenceFrame::m_pD3ddev = nullptr;
ID3DXMesh* ReferenceFrame::m_pMeshXAxis = nullptr;
ID3DXMesh* ReferenceFrame::m_pMeshYAxis = nullptr;
ID3DXMesh* ReferenceFrame::m_pMeshZAxis = nullptr;
UINT ReferenceFrame::m_nRefFrameIdx = 0;



ReferenceFrame::ReferenceFrame()
	: m_Origin(0.0, 0.0, 0.0)
	, m_Vx(1.0, 0.0, 0.0)
	, m_Vy(0.0, 1.0, 0.0)
	, m_Vz(0.0, 0.0, 1.0)
	, m_bSelected(false)
	, m_bVisible(true)
{
	m_strName.Format(_T("Frame N°%d"), m_nRefFrameIdx);
	m_nRefFrameIdx++;
}


ReferenceFrame::ReferenceFrame(CString strName)
	: m_Origin(0.0, 0.0, 0.0)
	, m_Vx(1.0, 0.0, 0.0)
	, m_Vy(0.0, 1.0, 0.0)
	, m_Vz(0.0, 0.0, 1.0)
	, m_strName(strName)
	, m_bSelected(false)
	, m_bVisible(true)
{
	m_nRefFrameIdx++;
}



void ReferenceFrame::ToGlobalCoord(Vertex& V_local)const
{
	Matrix R(m_Vx, m_Vy, m_Vz);
	R = R.Transpose();  // R must be a matrix constructed of column unitary orthogonal vectors

	V_local = m_Origin + R * V_local;
}


void ReferenceFrame::ToLocalCoord(Vertex& V_global)const
{
	Matrix R(m_Vx, m_Vy, m_Vz);  // R must be a matrix constructed of row unitary orthogonal vectors

	V_global = R * (V_global - m_Origin);
}


void ReferenceFrame::ToCylindricalCoord(const Vertex& V, double& R, double& Theta, double& Z_)const
{
	R = sqrt(V.x * V.x + V.y * V.y);
	Theta = atan2(V.y, V.x);
	Z_ = V.z;
}

void ReferenceFrame::ToSphericalCoord(const Vertex& V, double& R, double& Theta, double& Phi)const
{
	double SQRT = sqrt(V.x * V.x + V.y * V.y);
	Phi = atan2(SQRT, V.z);
	R = V.Magnitude();

	// 3 - Calculate Theta
	Theta = atan2(V.y, V.x);
}


void ReferenceFrame::Draw()const
{
	if (m_pD3ddev == nullptr)
		return;

	if (!m_bVisible)
		return;

	// Create the world matrix
	D3DXMATRIX matWorld, matFrame, matTrans, matScale;


    D3DXMatrixIdentity(&matFrame);

	

	// X axis
	matFrame._11 = m_Vx.x;
	matFrame._12 = m_Vx.y;
	matFrame._13 = m_Vx.z;

	// Y axis
	matFrame._21 = m_Vy.x;
	matFrame._22 = m_Vy.y;
	matFrame._23 = m_Vy.z;

	// Z axis
	matFrame._31 = m_Vz.x;
	matFrame._32 = m_Vz.y;
	matFrame._33 = m_Vz.z;

	

	m_pD3ddev->GetTransform(D3DTS_WORLD, &matWorld);


	float Scale = m_bSelected ? 0.15f : 0.05f;

	D3DXMatrixScaling(&matScale, Scale, Scale, Scale);
	D3DXMatrixTranslation(&matTrans, (float)m_Origin.x, (float)m_Origin.y, (float)m_Origin.z);

	matFrame = matFrame * matScale * matTrans * matWorld;


	m_pD3ddev->SetTransform(D3DTS_WORLD, &matFrame);


	// Get Previous states (lighting, Fill mode, FVF)
	DWORD dwPrevLighting, dwPrevFillMode, dwPrevFVF;
	m_pD3ddev->GetRenderState(D3DRS_LIGHTING, &dwPrevLighting);
	m_pD3ddev->GetRenderState(D3DRS_FILLMODE, &dwPrevFillMode);
	m_pD3ddev->GetFVF(&dwPrevFVF);

	// Froce the lighting to true, Fill mode to Solid and FVF to XYZ|NORMAL
	m_pD3ddev->SetRenderState(D3DRS_LIGHTING, TRUE);
	m_pD3ddev->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
	m_pD3ddev->SetFVF(D3DFVF_XYZ | D3DFVF_NORMAL);

	// Create the materials
	D3DMATERIAL9 mtrX, mtrY, mtrZ;
	ZeroMemory(&mtrX, sizeof(mtrX));
	ZeroMemory(&mtrY, sizeof(mtrY));
	ZeroMemory(&mtrZ, sizeof(mtrZ));

	mtrX.Ambient = D3DXCOLOR(0.5f, 0.0f, 0.0f, 1.0f);
	mtrX.Diffuse = D3DXCOLOR(1.0f, 0.0f, 0.0f, 1.0f);

	mtrY.Ambient = D3DXCOLOR(0.0f, 0.5f, 0.0f, 1.0f);
	mtrY.Diffuse = D3DXCOLOR(0.0f, 1.0f, 0.0f, 1.0f);

	mtrZ.Ambient = D3DXCOLOR(0.0f, 0.0f, 0.5f, 1.0f);
	mtrZ.Diffuse = D3DXCOLOR(0.0f, 0.0f, 1.0f, 1.0f);

	m_pD3ddev->SetMaterial(&mtrX);
	m_pMeshXAxis->DrawSubset(0);

	m_pD3ddev->SetMaterial(&mtrY);
	m_pMeshYAxis->DrawSubset(0);

	m_pD3ddev->SetMaterial(&mtrZ);
	m_pMeshZAxis->DrawSubset(0);


	// Restore the previous Render state
	m_pD3ddev->SetRenderState(D3DRS_LIGHTING, dwPrevLighting);
	m_pD3ddev->SetRenderState(D3DRS_FILLMODE, dwPrevFillMode);
	m_pD3ddev->SetFVF(dwPrevFillMode);

	// Reset the World transform
	m_pD3ddev->SetTransform(D3DTS_WORLD, &matWorld);
}



void ReferenceFrame::LoadGizmo(IDirect3DDevice9* pD3ddev)
{
	// Set the device pointer
	m_pD3ddev = pD3ddev;

	// 1. X Axis
	// Load resource to memory
	HRSRC hRes = FindResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MESH_X_AXIS), _T("MESH"));
	if (!hRes) return;

	HGLOBAL hData = LoadResource(AfxGetResourceHandle(), hRes);
	if (!hData) return;

	DWORD size = SizeofResource(AfxGetResourceHandle(), hRes);
	LPVOID pData = LockResource(hData);


	// Load the resource memory to the Mesh Object
	D3DXLoadMeshFromXInMemory(
		pData, size,
		D3DXMESH_MANAGED,
		m_pD3ddev,
		nullptr, nullptr, nullptr,
		nullptr,
		&m_pMeshXAxis);
	//=======================================================================================================

	// 1. Y Axis
	// Load resource to memory
	hRes = FindResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MESH_Y_AXIS), _T("MESH"));
	if (!hRes) return;

	hData = LoadResource(AfxGetResourceHandle(), hRes);
	if (!hData) return;

	size = SizeofResource(AfxGetResourceHandle(), hRes);
	pData = LockResource(hData);


	// Load the resource memory to the Mesh Object
	D3DXLoadMeshFromXInMemory(
		pData, size,
		D3DXMESH_MANAGED,
		m_pD3ddev,
		nullptr, nullptr, nullptr,
		nullptr,
		&m_pMeshYAxis);
	//=======================================================================================================

	// 1. Z Axis
	// Load resource to memory
	hRes = FindResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MESH_Z_AXIS), _T("MESH"));
	if (!hRes) return;

	hData = LoadResource(AfxGetResourceHandle(), hRes);
	if (!hData) return;

	size = SizeofResource(AfxGetResourceHandle(), hRes);
	pData = LockResource(hData);


	// Load the resource memory to the Mesh Object
	D3DXLoadMeshFromXInMemory(
		pData, size,
		D3DXMESH_MANAGED,
		m_pD3ddev,
		nullptr, nullptr, nullptr,
		nullptr,
		&m_pMeshZAxis);
	//=======================================================================================================
}


bool ReferenceFrame::IsValid() const
{
	if (m_Vx * m_Vy > 1.0E-4)
		return false;

	if (m_Vy * m_Vz > 1.0E-4)
		return false;

	if (m_Vz * m_Vx > 1.0E-4)
		return false;

	return true;
}


void ReferenceFrame::SetCoordinateRanges(const BEM_3D::Model& rModel)
{
	m_X_min = DBL_MAX;
	m_X_max = -DBL_MAX;

	m_Y_min = DBL_MAX;
	m_Y_max = -DBL_MAX;
	
	m_Z_min = DBL_MAX;
	m_Z_max = -DBL_MAX;

	// Cylindrincal Range
	m_Rc_min = DBL_MAX;
	m_Rc_max = -DBL_MAX;

	// Spherical Range
	m_Rs_min = DBL_MAX;
	m_Rs_max = -DBL_MAX;

	// Get a reference to the Model vertices

	const std::vector<Vertex*>& rVertices = rModel.GetVertices();
	for (int i = 0; i < rVertices.size(); i++)
	{
		Vertex* pV = rVertices[i];
		Vertex V = *pV;

		ToLocalCoord(V);

		// The Cartesian part
		// X
		if (V.x < m_X_min)
			m_X_min = V.x;
		if (V.x > m_X_max)
			m_X_max = V.x;
		// Y
		if (V.y < m_Y_min)
			m_Y_min = V.y;
		if (V.y > m_Y_max)
			m_Y_max = V.y;
		// Z
		if (V.z < m_Z_min)
			m_Z_min = V.z;
		if (V.z > m_Z_max)
			m_Z_max = V.z;

		// The Cylindrincal part
		double Rc = 0.0;
		double Theta_c = 0.0;
		double Z_ = 0.0;
		ToCylindricalCoord(V, Rc, Theta_c, Z_);

		// R
		if (Rc < m_Rc_min)
			m_Rc_min = Rc;
		if (Rc > m_Rc_max)
			m_Rc_max = Rc;


		// The Spherical part
		double Rs = 0.0;
		double Theta_s = 0.0;
		double Phi_s = 0.0;
		ToSphericalCoord(V, Rs, Theta_s, Phi_s);

		// R
		if (Rs < m_Rs_min)
			m_Rs_min = Rs;
		if (Rs > m_Rs_max)
			m_Rs_max = Rs;
	}
}



void ReferenceFrame::Serialize(CArchive& ar)
{
	m_Origin.Serialize(ar);
	m_Vx.Serialize(ar);
	m_Vy.Serialize(ar);
	m_Vz.Serialize(ar);


	if (ar.IsStoring())
	{
		ar << m_X_min;
		ar << m_X_max;
		ar << m_Y_min;
		ar << m_Y_max;
		ar << m_Z_min;
		ar << m_Z_max;
		ar << m_Rc_min;
		ar << m_Rc_max;
		ar << m_Rs_min;
		ar << m_Rs_max;
		ar << m_strName;
	}
	else
	{
		ar >> m_X_min;
		ar >> m_X_max;
		ar >> m_Y_min;
		ar >> m_Y_max;
		ar >> m_Z_min;
		ar >> m_Z_max;
		ar >> m_Rc_min;
		ar >> m_Rc_max;
		ar >> m_Rs_min;
		ar >> m_Rs_max;
		ar >> m_strName;
	}
}

		
