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
#include "DlgNormalTraction.h"


// CDlgNormalTraction dialog

IMPLEMENT_DYNAMIC(CDlgNormalTraction, CDialogEx)

CDlgNormalTraction::CDlgNormalTraction(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_NORMAL_TRACTION, pParent)
	, Tn(0)
{

}

CDlgNormalTraction::~CDlgNormalTraction()
{
}

void CDlgNormalTraction::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_TN, Tn);
}


BEGIN_MESSAGE_MAP(CDlgNormalTraction, CDialogEx)
END_MESSAGE_MAP()


// CDlgNormalTraction message handlers
