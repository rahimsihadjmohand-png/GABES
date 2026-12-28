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
#include "GABES.h"
#include "afxdialogex.h"
#include "DlgSetMeshType.h"
#include "Model.h"

// CDlgSetMeshType dialog

IMPLEMENT_DYNAMIC(CDlgSetMeshType, CDialogEx)

CDlgSetMeshType::CDlgSetMeshType(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_MESH_TYPE, pParent)
	, nMeshType((int)BEM_3D::Model::m_MeshType)
{

}

CDlgSetMeshType::~CDlgSetMeshType()
{
}

void CDlgSetMeshType::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_CBIndex(pDX, IDC_COMBO_MESH_TYPE, nMeshType);
}


BEGIN_MESSAGE_MAP(CDlgSetMeshType, CDialogEx)
END_MESSAGE_MAP()


// CDlgSetMeshType message handlers

void CDlgSetMeshType::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::OnOK();


	BEM_3D::Model::m_MeshType = (BEM_3D::MESH_TYPE)nMeshType;
}
