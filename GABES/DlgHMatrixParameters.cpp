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
#include "DlgHMatrixParameters.h"


using BEM_3D::Model;


// CDlgHMatrixParameters dialog

IMPLEMENT_DYNAMIC(CDlgHMatrixParameters, CDialogEx)

CDlgHMatrixParameters::CDlgHMatrixParameters(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_HMATRIX_PARAMETERS, pParent)
{

}

CDlgHMatrixParameters::~CDlgHMatrixParameters()
{
}

void CDlgHMatrixParameters::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_CBIndex(pDX, IDC_COMBO_CLMODE, Model::m_clmode);
	DDX_Text(pDX, IDC_EDIT_ACA_TOL, Model::m_ACA_tol);
	DDX_Text(pDX, IDC_EDIT_ETA, Model::m_Eta);
	DDX_Text(pDX, IDC_EDIT_CLF, Model::m_clf);
}


BEGIN_MESSAGE_MAP(CDlgHMatrixParameters, CDialogEx)
END_MESSAGE_MAP()


// CDlgHMatrixParameters message handlers
