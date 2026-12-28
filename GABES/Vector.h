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


namespace BEM_3D
{
	class Vector
	{
	public:
		// Constructors;
		Vector();
		Vector(double x_, double y_, double z_);
		
		virtual ~Vector() {}

		// getters
		double Magnitude()const;
		Vector UnitVector()const;

		// Modifiers
		void Normalize();
		void Set(double x_, double y_, double z_);

		// operators
		// binary operators
		Vector operator * (double fac)const;        // multiplication by a real
		Vector operator / (double fac)const;        // division by a real
		Vector operator + (const Vector& rhs)const; // vector addition
		Vector operator - (const Vector& rhs)const; // vector subtraction
		Vector& operator += (const Vector& rhs);    // vector incrementation
		Vector& operator -= (const Vector& rhs);    // vector decrementation
		double operator * (const Vector& rhs)const; // dot product
		Vector operator ^ (const Vector& rhs)const; // cross product
		// index
		double operator [] (int k)const;
		double& operator [] (int k);
		// logilal
		bool operator == (const Vector& rhs)const; // Check if V1 == V2
		bool operator != (const Vector& rhs)const; // Check if V1 != V2


		// Storage 
		void Serialize(CArchive& ar);

	public:
		double x;
		double y;
		double z;
	};
};



