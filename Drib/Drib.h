#pragma once

class Drib {
private:
	int fullNumber;
	int upper;
	int lower;
public:
	Drib();

	Drib(int upper, int lower);

	Drib(int fullNumber, int upper, int lower);

	Drib(float value);

	void normalize();

	void toFraction();


	void toSameLower(Drib& other);

	Drib operator+(Drib& other);
	Drib& operator+=(Drib& other);

	Drib operator-(Drib& other);
	Drib& operator-=(Drib& other);

	Drib operator*(Drib& other);
	Drib& operator*=(Drib& other);

	Drib operator/(Drib& other);
	Drib& operator/=(Drib& other);

	bool operator<(Drib& other);
	bool operator>(Drib& other);

	bool operator==(Drib& other);
	bool operator!=(Drib& other);

	bool operator<=(Drib& other);
	bool operator>=(Drib& other);

	operator float();

	Drib operator+(float value);
	Drib& operator+=(float value);

	Drib operator-(float value);
	Drib& operator-=(float value);




	friend std::ostream& operator<<(std::ostream& os, const Drib& drib) {
		if (drib.fullNumber != 0) {
			os << drib.fullNumber << "_";
		}
		os << drib.upper << "/" << drib.lower;
		return os;
	}
};
