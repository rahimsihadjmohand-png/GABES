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
#include "InfoTab.h"


// CInfoPanel
#define ID_INFO_PANEL 13111961 
#define ID_TAB_CTRL   21061969


class CInfoPanel : public CDockablePane
{
	DECLARE_DYNAMIC(CInfoPanel)

public:
	CInfoPanel();
	virtual ~CInfoPanel();



	void UpdateInfo() 
	{ 
		m_InfoTab.UpdateInfo(); 
	}

public:
	CInfoTab m_InfoTab;

protected:
	DECLARE_MESSAGE_MAP()

	virtual BOOL CanBeClosed() const override;


public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};


