#pragma once

constexpr float MIN_LENGTH = 1e-6;

class Vector3
{

    // The following members (attributes and methods) can be accessed from outside the class
public:

    float x, y, z;

    // Default constructor
    Vector3();

    // Declaration of the constructor
    Vector3(float x_, float y_, float z_);

    // Overload for the sum operator
    Vector3 operator+(const Vector3& other) const;

    // Overload for the subtraction operator
    Vector3 operator-(const Vector3& other) const;

    // Overload for the division operator
    Vector3 operator/(float scalar) const;

    // Overload for the multiplication operator
    Vector3 operator*(float scalar) const;

    Vector3& operator+=(const Vector3 & other);
    Vector3& operator-=(const Vector3& other);
    Vector3& operator*=(float scalar);
    Vector3& operator/=(float scalar);

    // Method to calculate the length

    [[nodiscard]] float getLength() const;

    Vector3& normalize();
    Vector3& cross(const Vector3& other);


};

// Function for the dot product
float dot(const Vector3& v1, const Vector3& v2);

// Function for the cross product
Vector3 cross(const Vector3& v1, const Vector3& v2);

Vector3 normalize(const Vector3& v1);

Vector3 lerp(const Vector3& start, const Vector3& end, float t);

Vector3 getRandomDirection();

Vector3 getRandomDirectionInHemisphere(const Vector3& normal);