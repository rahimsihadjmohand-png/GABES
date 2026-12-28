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
#include "Vector.h"

namespace BEM_3D
{
	class Matrix
	{
	public:
		Matrix();
		Matrix(double __11, double __12, double __13,
			   double __21, double __22, double __23,
			   double __31, double __32, double __33);

		Matrix(const Vector& row1, const Vector& row2, const Vector& row3);


		// Operators 
		Matrix operator + (double val)const;
		Matrix operator - (double val)const;
		Matrix operator * (double val)const;
		Matrix operator / (double val)const;

		Matrix operator + (const Matrix& rhs)const;
		Matrix operator - (const Matrix& rhs)const;
		Matrix operator * (const Matrix& rhs)const;

		void operator += (const Matrix& rhs);
		void operator -= (const Matrix& rhs);
		void operator *= (double val);

		Vector operator * (const Vector& V)const;


		static Matrix Identity();
		static Matrix TensorProduct(const Vector& V1, const Vector& V2);
		Matrix Transpose()const;
		Vector GetLineVector(int nLine)const;   // nLine is 0 based index
		Vector GetColumnVector(int nColumn)const; // nLine is 0 based index

		double Get(int i, int j)const; // Get the entry by line and column zero based indices

		double Frobenius()const;


		// Storage 
		void Serialize(CArchive& ar);

	public:
		double _11, _12, _13;
		double _21, _22, _23;
		double _31, _32, _33;
	};
};


