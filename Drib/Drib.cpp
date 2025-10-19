#include <iostream>
#include "Drib.h"

Drib::Drib() {
	fullNumber = 0;
	upper = 0;
	lower = 0;
}

Drib::Drib(int upper, int lower) {
	fullNumber = 0;
	this->upper = upper;
	this->lower = lower;
}

Drib::Drib(int fullNumber, int upper, int lower) {
	this->fullNumber = fullNumber;
	this->upper = upper;
	this->lower = lower;
}

Drib::Drib(float value) {
	fullNumber = (int)value;
	float fractional = value - fullNumber;
	const int precition = 100;
	upper = (int)precition * fractional;
	lower = precition;

	normalize();
}

void Drib::normalize() {
	if (upper >= lower) {
		fullNumber += (upper / lower);
		upper = upper % lower;
	}
	if (upper < 0 && fullNumber > 0) {
		fullNumber--;
		upper += lower;
	}
}

void Drib::toFraction() {
	normalize();

	if (fullNumber == 0) {
		return;
	}
	upper += lower * fullNumber;
	fullNumber = 0;
}

void Drib::toSameLower(Drib& other) {
	this->toFraction();
	other.toFraction();

	int commonLower = this->lower * other.lower;

	upper = upper * other.lower;
	other.upper = other.upper * lower;
	
	lower = commonLower;
	other.lower = commonLower;

}

Drib Drib::operator+(Drib& other) {
	this->toSameLower(other);

	int newUpper = upper + other.upper;
	int newLower = lower;

	Drib result(newUpper, newLower);

	result.normalize();

	return result;
}

Drib& Drib::operator+=(Drib& other) {
	this->toSameLower(other);
	upper += other.upper;
	normalize();

	return *this;
}

Drib Drib::operator-(Drib& other) {
	this->toSameLower(other);

	int newUpper = upper - other.upper;
	int newLower = lower;

	Drib result(newUpper, newLower);

	result.normalize();

	return result;
}

Drib& Drib::operator-=(Drib& other) {
	this->toSameLower(other);
	upper -= other.upper;
	normalize();

	return *this;
}

Drib Drib::operator*(Drib& other) {
	this->toFraction();
	other.toFraction();
	int newUpper = this->upper * other.upper;
	int newLower = this->lower * other.lower;
	Drib result(newUpper, newLower);
	result.normalize();
	return result;
}
Drib& Drib::operator*=(Drib& other) {
	this->toFraction();
	other.toFraction();
	upper *= other.upper;
	lower *= other.lower;
	normalize();

	return *this;
}

Drib Drib::operator/(Drib& other) {
	this->toFraction();
	other.toFraction();
	int newUpper = this->upper * other.lower;
	int newLower = this->lower * other.upper;
	Drib result(newUpper, newLower);
	result.normalize();
	return result;
}

Drib& Drib::operator/=(Drib& other) {
	this->toFraction();
	other.toFraction();
	upper *= other.lower;
	lower *= other.upper;
	normalize();

	return *this;
}

bool Drib::operator>(Drib& other) {
	this->toFraction();
	other.toFraction();
	int leftValue = this->fullNumber * this->lower + this->upper;
	int rightValue = other.fullNumber * other.lower + other.upper;
	leftValue *= other.lower;
	rightValue *= this->lower;
	return leftValue > rightValue;
}

bool Drib::operator==(Drib& other) {
	this->toFraction();
	other.toFraction();
	int leftValue = this->fullNumber * this->lower + this->upper;
	int rightValue = other.fullNumber * other.lower + other.upper;
	leftValue *= other.lower;
	rightValue *= this->lower;
	return leftValue == rightValue;
}

bool Drib::operator>=(Drib& other) {
	return (*this > other || *this == other);
}

bool Drib::operator!=(Drib& other) {
	return !(*this == other);
}


bool Drib::operator<(Drib& other) {
	return (!(*this > other) && !(*this == other));
}

bool Drib::operator<=(Drib& other) {
	return (*this < other || *this == other);
}

Drib::operator float() {
	int totalUpper = lower * fullNumber + upper;
	return (float)totalUpper / lower;
}

Drib Drib::operator+(float value) {
	Drib temp(value);
	return *this + temp;
}
Drib& Drib::operator+=(float value) {
	Drib temp(value);
	*this += temp;
	return *this;
}

Drib Drib::operator-(float value) {
	Drib temp(value);
	return *this - temp;
}
Drib& Drib::operator-=(float value) {
	Drib temp(value);
	*this -= temp;
	return *this;
}


