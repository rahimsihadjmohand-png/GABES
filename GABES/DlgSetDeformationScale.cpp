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
#include "DlgSetDeformationScale.h"


// CDlgSetDeformationScale dialog

IMPLEMENT_DYNAMIC(CDlgSetDeformationScale, CDialogEx)

CDlgSetDeformationScale::CDlgSetDeformationScale(BEM_3D::Model* _pModel, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_SET_DEFORMATION_SCALE, pParent)
	, pModel(_pModel)
	, Scale(BEM_3D::Vertex::m_DeformationScale)
{

}

CDlgSetDeformationScale::~CDlgSetDeformationScale()
{
}

void CDlgSetDeformationScale::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_AUTO_COMPUTE, chkAutoCompute);
	DDX_Control(pDX, IDC_EDIT_SCALE, editScale);
	DDX_Text(pDX, IDC_EDIT_SCALE, Scale);

	editScale.SetReadOnly(chkAutoCompute.GetCheck() == BST_CHECKED);
}


BEGIN_MESSAGE_MAP(CDlgSetDeformationScale, CDialogEx)
	ON_BN_CLICKED(IDC_CHECK_AUTO_COMPUTE, &CDlgSetDeformationScale::OnBnClickedCheckAutoCompute)
END_MESSAGE_MAP()


// CDlgSetDeformationScale message handlers

void CDlgSetDeformationScale::OnBnClickedCheckAutoCompute()
{
	// TODO: Add your control notification handler code here
	editScale.SetReadOnly(chkAutoCompute.GetCheck() == BST_CHECKED);

	if (chkAutoCompute.GetCheck() != BST_CHECKED)
		return;

	// Loop through the vertices and Calculate the Highest Displacement
	double U = 0.0;
	for (BEM_3D::Vertex* pV : pModel->GetVertices())
	{
		if (U < pV->U.Magnitude())
			U = pV->U.Magnitude();
	}

	if (U == 0.0)
		return;

	Scale = 10.0 / U;

	UpdateData(false);
}

void CDlgSetDeformationScale::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::OnOK();


	BEM_3D::Vertex::m_DeformationScale = Scale;
}
