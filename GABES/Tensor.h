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
#include "Matrix.h"

namespace BEM_3D
{
	class Tensor : public Matrix
	{
	public:
		Tensor();
		Tensor(double __11, double __22, double __33, double __12, double __13, double __23);
		Tensor(const Matrix& rhs);
		virtual ~Tensor() {}

		// Calculates the principal stress tensor
		double Principal(int k)const; // k = 0, 1, 2 the index of the principal value
		Vector Principal()const;
		void Principal(Vector& rhs)const;

		// Calculates the Tresca equivalent stress
		double Tresca()const;

		// Calculates the von-Mises equivalent stress
		double VonMises()const;

	private:
		// The tensor invarients
		double _I1()const;
		double _I2()const;
		double _I3()const;
	};
};


