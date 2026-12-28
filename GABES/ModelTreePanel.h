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
#include "GABESDoc.h"
#include "GABESView.h"

// CSubSetsPanel

#define ID_SUBSETS_PANEL 14071990
#define ID_TREE_CTRL     14071991


class CModelTreePanel : public CDockablePane
{
	DECLARE_DYNAMIC(CModelTreePanel)

public:
	CModelTreePanel();
	virtual ~CModelTreePanel();



	void InitTreeCtrl();
	void UpdateTreeCtrl();

public:
	CTreeCtrl m_TreeCtrl;   // The Tree control of the Panel
	CImageList m_ImageList; // This is the Image list of the Tree Control
	CGABESDoc* m_pDoc;
	CGABESView* m_pView;


protected:
	DECLARE_MESSAGE_MAP()

	virtual BOOL CanBeClosed() const override;

private:
	HTREEITEM m_hModelItem;
	HTREEITEM m_hFramesItem;

public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	afx_msg void OnItemRename();
	afx_msg void OnItemDelete();
	afx_msg void OnFramesToggleShow();
};


