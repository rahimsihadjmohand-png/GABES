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
#include "BoundarySubset.h"

// CDlgSubsetBCs dialog

class CDlgSubsetBCs : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSubsetBCs)

public:
	CDlgSubsetBCs(BEM_3D::BoundarySubset& rSubset, CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgSubsetBCs();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_SUBSET_BCS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	void UpdateControlsState(); // Enables or Disables Controls

	DECLARE_MESSAGE_MAP()
public:
	BEM_3D::BoundarySubset& m_rSubset;

	CString strSubsetName;

	BOOL bNormalDisp;
	BOOL bNormalTrac;
	BOOL bFixedUx;
	BOOL bFixedUy;
	BOOL bFixedUz;
	
	double Un;
	double Ux;
	double Uy;
	double Uz;

	double Tn;
	double Tx;
	double Ty;
	double Tz;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCheckUn();
	afx_msg void OnBnClickedCheckTn();
	afx_msg void OnBnClickedCheckU1();
	afx_msg void OnBnClickedCheckU2();
	afx_msg void OnBnClickedCheckU3();
	virtual void OnOK();
};
