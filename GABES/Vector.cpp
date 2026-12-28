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
#include "Vector.h"


using namespace BEM_3D;


Vector::Vector()
	: x(0.0)
	, y(0.0)
	, z(0.0)
{

}


Vector::Vector(double x_, double y_, double z_)
	: x(x_)
	, y(y_)
	, z(z_)
{

}


double Vector::Magnitude()const
{
	return sqrt((x * x) + (y * y) + (z * z));
}


Vector Vector::UnitVector()const
{
	// Compute the Magnitude
	double V = Magnitude();

	return Vector(x / V, y / V, z / V);
}



void Vector::Normalize()
{
	double V = Magnitude();

	x = x / V;
	y = y / V;
	z = z / V;
}


void Vector::Set(double x_, double y_, double z_)
{
	x = x_;
	y = y_;
	z = z_;
}


Vector Vector::operator * (double fac)const
{
	return Vector(x * fac, y * fac, z * fac);
}

Vector Vector::operator / (double fac)const
{
	return Vector(x / fac, y / fac, z / fac);
}

Vector Vector::operator + (const Vector& rhs)const
{
	return Vector(x + rhs.x, y + rhs.y, z + rhs.z);
}

Vector Vector::operator - (const Vector& rhs)const
{
	return Vector(x - rhs.x, y - rhs.y, z - rhs.z);
}

Vector& Vector::operator += (const Vector& rhs)
{
	Set(x + rhs.x, y + rhs.y, z + rhs.z);
	return *this;
}

Vector& Vector::operator -= (const Vector& rhs)
{
	Set(x - rhs.x, y - rhs.y, z - rhs.z);
	return *this;
}

double Vector::operator * (const Vector& rhs)const
{
	return (x * rhs.x + y * rhs.y + z * rhs.z);
}

Vector Vector::operator ^ (const Vector& rhs)const
{
	double X = y * rhs.z - rhs.y * z;
	double Y = z * rhs.x - rhs.z * x;
	double Z = x * rhs.y - rhs.x * y;

	return Vector(X, Y, Z);
}


double Vector::operator [] (int k)const
{
	switch (k)
	{
	case 0:
		return x;

	case 1:
		return y;

	case 2:
		return z;


	default:
		break;
	}

	return 0.0; // impossible value
}

double& Vector::operator [] (int k)
{
	switch (k)
	{
	case 0:
		return x;

	case 1:
		return y;

	case 2:
		return z;


	default:
		break;
	}

	return x; // impossible value
}


bool Vector::operator == (const Vector& rhs)const
{
	return x == rhs.x && y == rhs.y && z == rhs.z;
}

bool Vector::operator != (const Vector& rhs)const
{
	return x != rhs.x || y != rhs.y || z != rhs.z;
}


void Vector::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << x;
		ar << y;
		ar << z;
	}
	else
	{
		ar >> x;
		ar >> y;
		ar >> z;
	}
}