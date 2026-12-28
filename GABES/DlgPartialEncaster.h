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
#include "afxdialogex.h"


// CDlgPartialEncaster dialog

class CDlgPartialEncaster : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgPartialEncaster)

public:
	CDlgPartialEncaster(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgPartialEncaster();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_PARTIAL_ENCASTER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	BOOL bEncasterUx;
	BOOL bEncasterUy;
	BOOL bEncasterUz;
};
