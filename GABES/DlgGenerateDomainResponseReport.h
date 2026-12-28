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
#include "GABESDoc.h"
#include "DlgGeneratePointGrid.h"



// CDlgGenerateDomainResponseReport dialog

class CDlgGenerateDomainResponseReport : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgGenerateDomainResponseReport)

public:
	CDlgGenerateDomainResponseReport(CGABESDoc* pDoc, CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgGenerateDomainResponseReport();

	// This function is called before showing the dialog 
	// It does nearly the same Job as the constructor in case of a modal dialog box
	void InitModlessDialog();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_GENERATE_DOMAIN_RESPONSE_REPORT };
#endif

protected:
	CDlgGeneratePointGrid m_DlgGenPtsGrid;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CButton RadioInputFile;
	CButton RadioGenerateGrid;
	BOOL    bUseInputFile;
	CEdit   EditInputFile;
	CButton BtnInputFile;
	CButton BtnGridGeneration;
	CString strInputFile;
	CString strOutputFile;
	CGABESDoc* m_pDoc;
	BEM_3D::Model& m_rModel;
	BEM_3D::ReferenceFrame* m_pCurrFrame;
	std::vector<BEM_3D::Vertex> m_TrackNodes;

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedRadioInputFile();
	afx_msg void OnBnClickedRadioGenerateGrid();
	afx_msg void OnBnClickedButtonInputFile();
	virtual void OnOK();

	void GetTrackPointsFromInputFile();

	BOOL bU1;
	BOOL bU2;
	BOOL bU3;
	BOOL bU;

	BOOL bSig_11;
	BOOL bSig_22;
	BOOL bSig_33;
	BOOL bSig_12;
	BOOL bSig_23;
	BOOL bSig_31;
	BOOL bSig_I;
	BOOL bSig_II;
	BOOL bSig_III;
	BOOL bSig_Mises;
	BOOL bSig_Tresca;
	
	BOOL bEps_11;
	BOOL bEps_22;
	BOOL bEps_33;
	BOOL bEps_12;
	BOOL bEps_23;
	BOOL bEps_31;
	BOOL bEps_I;
	BOOL bEps_II;
	BOOL bEps_III;

	int nFrame;
	int nCoordSys;
	CComboBox cmbRefFrames;
	CComboBox cmbCoordSys;
	afx_msg void OnCbnSelchangeComboRefFrames();
	virtual void OnCancel();
	afx_msg void OnBnClickedButtonOpenGridGenerationDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};
