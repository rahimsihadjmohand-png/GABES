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
#include "InfoPanel.h"


// CInfoPanel

IMPLEMENT_DYNAMIC(CInfoPanel, CDockablePane)

CInfoPanel::CInfoPanel()
{

}

CInfoPanel::~CInfoPanel()
{
}


BEGIN_MESSAGE_MAP(CInfoPanel, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CInfoPanel message handlers



int CInfoPanel::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_InfoTab.CreateEx(TCS_EX_FLATSEPARATORS, WS_CHILD | WS_BORDER | WS_VISIBLE ,
		CRect(0, 0, 0, 0), this, ID_TAB_CTRL);

	// Set its font to match the app’s GUI font ---
	CFont* pFont = CFont::FromHandle((HFONT)::GetStockObject(DEFAULT_GUI_FONT));
	m_InfoTab.SetFont(pFont, TRUE);

	return 0;
}

void CInfoPanel::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
	// Resize the Tab Control to occupy the Panel client area
	m_InfoTab.MoveWindow(0, 0, cx, cy);
}


BOOL CInfoPanel::CanBeClosed() const
{
	return FALSE;   // 🔒 prevents closing (docked AND floating)
}



BOOL CInfoPanel::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class

	LPNMHDR pNmhdr = (LPNMHDR)lParam;

	if (pNmhdr->hwndFrom == m_InfoTab.GetSafeHwnd())
	{
		if (pNmhdr->code == TCN_SELCHANGE)
		{
			m_InfoTab.Invalidate();
		}
	}


	return CDockablePane::OnNotify(wParam, lParam, pResult);
}
