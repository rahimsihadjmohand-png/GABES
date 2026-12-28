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
#include "Model.h"
#include "DlgSolverParameters.h"
#include "DlgHMatrixViewer.h"


using BEM_3D::SOLVER;
using BEM_3D::Model;


// CDlgSolverParameters dialog

IMPLEMENT_DYNAMIC(CDlgSolverParameters, CDialogEx)

CDlgSolverParameters::CDlgSolverParameters(CWnd* pParent)
	: CDialogEx(IDD_DLG_SOLVER_PARAMETERS, pParent)
{

}

CDlgSolverParameters::~CDlgSolverParameters()
{
	
}

void CDlgSolverParameters::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_HLU_TOL, Model::m_HLU_tol);
	DDX_Text(pDX, IDC_EDIT_GMRES_TOL, Model::m_GMRES_tol);
	DDX_Text(pDX, IDC_EDIT_PRECOND_TOL, Model::m_Precond_tol);
	DDX_Control(pDX, IDC_EDIT_STEPS, edt_steps);
	DDX_Control(pDX, IDC_SPIN_STEPS, spn_steps);
	DDX_Check(pDX, IDC_CHECK_SET_MAX_STEPS, Model::m_bSetMaxIter);
	DDX_Text(pDX, IDC_EDIT_STEPS, Model::m_maxiter);
	DDX_Control(pDX, IDC_COMBO_SOLVER, combo_solvers);
	DDX_Control(pDX, IDC_EDIT_HLU_TOL, edt_HLU_tol);
	DDX_Control(pDX, IDC_CHECK_SET_MAX_STEPS, chk_SetMaxIter);
	DDX_Control(pDX, IDC_EDIT_GMRES_TOL, edt_GMRES_tol);
	DDX_Control(pDX, IDC_EDIT_PRECOND_TOL, edt_Precond_tol);

	if (pDX->m_bSaveAndValidate)
	{
		int nSolver = -1;
		DDX_CBIndex(pDX, IDC_COMBO_SOLVER, nSolver);
		Model::m_solver = (BEM_3D::SOLVER)nSolver;
	}
	else
	{
		int nSolver = (int)Model::m_solver;
		DDX_CBIndex(pDX, IDC_COMBO_SOLVER, nSolver);
	}	
}


BEGIN_MESSAGE_MAP(CDlgSolverParameters, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_SOLVER, &CDlgSolverParameters::OnCbnSelchangeComboSolver)
	ON_BN_CLICKED(IDC_CHECK_SET_MAX_STEPS, &CDlgSolverParameters::OnBnClickedCheckSetMaxSteps)
END_MESSAGE_MAP()


// CDlgSolverParameters message handlers

BOOL CDlgSolverParameters::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here

	edt_HLU_tol.EnableWindow(Model::m_solver == SOLVER::H_LU);
	chk_SetMaxIter.EnableWindow(Model::m_solver == SOLVER::GMRES);
	edt_steps.EnableWindow(Model::m_bSetMaxIter && Model::m_solver == SOLVER::GMRES);
	spn_steps.EnableWindow(Model::m_bSetMaxIter && Model::m_solver == SOLVER::GMRES);
	edt_GMRES_tol.EnableWindow(Model::m_solver == SOLVER::GMRES);
	edt_Precond_tol.EnableWindow(Model::m_solver == SOLVER::GMRES);


	spn_steps.SetRange(1, SHORT_MAX);

	
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgSolverParameters::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class
	CDialogEx::OnOK();

	//Model::m_Solver = (BEM_3D::SOLVER)nSolver;
}

void CDlgSolverParameters::OnCbnSelchangeComboSolver()
{
	// TODO: Add your control notification handler code here
	UpdateData();

	edt_HLU_tol.EnableWindow(Model::m_solver == SOLVER::H_LU);
	chk_SetMaxIter.EnableWindow(Model::m_solver == SOLVER::GMRES);
	edt_steps.EnableWindow(Model::m_bSetMaxIter && Model::m_solver == SOLVER::GMRES);
	spn_steps.EnableWindow(Model::m_bSetMaxIter && Model::m_solver == SOLVER::GMRES);
	edt_GMRES_tol.EnableWindow(Model::m_solver == SOLVER::GMRES);
	edt_Precond_tol.EnableWindow(Model::m_solver == SOLVER::GMRES);
}


void CDlgSolverParameters::OnBnClickedCheckSetMaxSteps()
{
	// TODO: Add your control notification handler code here
	UpdateData();

	edt_HLU_tol.EnableWindow(Model::m_solver == SOLVER::H_LU);
	chk_SetMaxIter.EnableWindow(Model::m_solver == SOLVER::GMRES);
	edt_steps.EnableWindow(Model::m_bSetMaxIter && Model::m_solver == SOLVER::GMRES);
	spn_steps.EnableWindow(Model::m_bSetMaxIter && Model::m_solver == SOLVER::GMRES);
	edt_GMRES_tol.EnableWindow(Model::m_solver == SOLVER::GMRES);
	edt_Precond_tol.EnableWindow(Model::m_solver == SOLVER::GMRES);
}
