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
#include "Model.h"
#include "Solver_H2LIB.h"
// CDlgWaitSolver dialog



class CDlgWaitSolver : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgWaitSolver)

public:
	CDlgWaitSolver(BEM_3D::Model* _pModel, CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgWaitSolver();

	void StartSolver(); // Does the same thing as OnInitDialog()


// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_WAIT_SOLVER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	void FormatTime();
	LARGE_INTEGER ticksStart, ticksFreq;
	LARGE_INTEGER ticksHMatStart, ticksSolverStart;

	DECLARE_MESSAGE_MAP()
public:
	CProgressCtrl PrgsAdvance;
	
	CString strTime;
	CButton btnOk;

	SolverThreadData m_STHD;
	CString str_RHS_time;
	CString str_HMAT_time;
	CString str_SOLV_time;


	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnRHSVectorConstructed(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnHMatrixConstructed(WPARAM wParam, LPARAM lParam);
	virtual void OnCancel();
	virtual void OnOK();

};
