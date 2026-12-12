#include <math.h>
struct Vec3 {
    double x, y, z;

    // Basic vector operations.

    Vec3 operator+(const Vec3& rhs) const {
        return {this->x + rhs.x, this->y + rhs.y, this->z + rhs.z};
    }

    Vec3 operator-(const Vec3& rhs) const {
        return {this->x - rhs.x, this->y - rhs.y, this->z - rhs.z};
    }

    Vec3 operator*(const float f) const {
        return {this->x * f, this->y * f, this->z * f};
    }

    Vec3 operator/(double scalar) const {
        return {x / scalar, y / scalar, z / scalar};
    }

    Vec3& operator+=(const Vec3& rhs) {
        this->x += rhs.x;
        this->y += rhs.y;
        this->z += rhs.z;
        return *this;
    }
    Vec3& operator-=(const Vec3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    double dot(const Vec3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    double lengthSquared() const {
        return dot(*this);
    }

    double length() const {
        return std::sqrt(lengthSquared());
    }

    Vec3 normalized() const {
        return *this * (1.0 / length());
    }
};

struct Body {
    double mass;

    Vec3 position;
    Vec3 velocity;
    Vec3 acceleration;
};

