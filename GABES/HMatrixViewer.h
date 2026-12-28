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
#include "Model.h"
#include "Solver_H2LIB.h"


using BEM_3D::Model;
using BEM_3D::Vertex;

// HMatrixViewer

class CHMatrixViewer : public CWnd
{
	DECLARE_DYNAMIC(CHMatrixViewer)

public:
	CHMatrixViewer(const BEM_3D::Model* pModel);
	virtual ~CHMatrixViewer();


	void Update();
	void CreateWnd(CWnd* pParent);



protected:
	DECLARE_MESSAGE_MAP()
	const Model* m_pModel;
	pcluster m_pRowCl;
	pcluster m_pColCl;
	pblock m_pRootBlock;
	unsigned m_cx;
	unsigned m_cy;

public:
	void CleanUp();

	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


