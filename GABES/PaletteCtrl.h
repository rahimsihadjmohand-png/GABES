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

#define ID_PALETTE_WINDOW        2002 // ID for the palette sub-window of the internal stress dialog



// CPaletteCtrl


class CPaletteCtrl : public CWnd
{
	DECLARE_DYNAMIC(CPaletteCtrl)

public:
	CPaletteCtrl();
	virtual ~CPaletteCtrl();


	void SetModel(BEM_3D::Model* pModel);

	BOOL Create(CWnd* pParent, const CRect& rc);
	void Update();

protected:
	static CString m_strClassName;
	static BOOL m_bClassRegistrated;
	BEM_3D::Model* m_pModel;
	double m_MaxValue;
	double m_MinValue;

public:
	static int m_nNumDecimals; // The number of decimals
	static int m_nFmt; // 0: Floating Point Format , 1: Exponontial Fromat


protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
};


