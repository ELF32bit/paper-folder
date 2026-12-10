#ifndef MATH_MATRIX2X2_H
#define MATH_MATRIX2X2_H

#include "vector2.h"

#define MATRIX2X2_EPSILON \
	VECTOR2_EPSILON

typedef struct Matrix2x2 {
	union {
		struct { Vector2 x, y; };
		struct {
			real m00, m01;
			real m10, m11;
		};
		Vector2 columns[2];
		real elements[2][2];
		real components[4];
	};
} Matrix2x2;

/* ========================================================================= */
/* Creation                                                                  */
/* ========================================================================= */

static inline Matrix2x2 matrix2x2_zero(void) {
	Matrix2x2 m;
	m.x = vector2_zero();
	m.y = vector2_zero();
	return m;
}

static inline
Matrix2x2 matrix2x2_from_columns(
	Vector2 x, Vector2 y)
{
	Matrix2x2 m;
	m.x = x;
	m.y = y;
	return m;
}

static inline
Matrix2x2 matrix2x2_from_components(
	real m00, real m01,
	real m10, real m11)
{
	Matrix2x2 m;
	m.x = vector2_from_components(m00, m01);
	m.y = vector2_from_components(m10, m11);
	return m;
}

static inline Matrix2x2 matrix2x2_identity(void) {
	return matrix2x2_from_columns(
		vector2_from_components(1.0, 0.0),
		vector2_from_components(0.0, 1.0));
}

static inline
Matrix2x2 matrix2x2_from_rotation(real radians) {
	real c = COS(radians), s = SIN(radians);
	return matrix2x2_from_columns(
		vector2_from_components(c, s),
		vector2_from_components(-s, c));
}

static inline
Matrix2x2 matrix2x2_from_rotation_degrees(real degrees) {
	return matrix2x2_from_rotation(REAL_RADIANS(degrees));
}

static inline
Matrix2x2 matrix2x2_from_scale(Vector2 scale) {
	return matrix2x2_from_columns(
		vector2_from_components(scale.x, 0.0),
		vector2_from_components(0.0, scale.y));
}

/* ========================================================================= */
/* Operators                                                                 */
/* ========================================================================= */

static inline Vector2 matrix2x2_multiply_vector2(Matrix2x2 a, Vector2 b) {
	return vector2_from_components(
		a.m00 * b.x + a.m10 * b.y,
		a.m01 * b.x + a.m11 * b.y);
}

static inline Matrix2x2 matrix2x2_multiply(Matrix2x2 a, Matrix2x2 b) {
	return matrix2x2_from_components(
		a.m00 * b.m00 + a.m10 * b.m01,
		a.m01 * b.m00 + a.m11 * b.m01,
		a.m00 * b.m10 + a.m10 * b.m11,
		a.m01 * b.m10 + a.m11 * b.m11);
}

/* ========================================================================= */
/* Methods                                                                   */
/* ========================================================================= */

static inline Matrix2x2 matrix2x2_orthonormalize(Matrix2x2 m) {
	Vector2 x = vector2_normalize(m.x);
	return matrix2x2_from_columns(x,
		vector2_orthogonal(x));
}

static inline Matrix2x2 matrix2x2_transpose(Matrix2x2 m) {
	return matrix2x2_from_columns(
		vector2_from_components(m.m00, m.m10),
		vector2_from_components(m.m01, m.m11));
}

static inline Matrix2x2 matrix2x2_inverse(Matrix2x2 m) {
	real determinant = m.m00 * m.m11 - m.m10 * m.m01;
	if (ABS(determinant) < MATRIX2X2_EPSILON)
		return matrix2x2_identity();

	Vector2 X = vector2_from_components(m.m11, -m.m01);
	Vector2 Y = vector2_from_components(-m.m10, m.m00);

	return matrix2x2_from_columns(
		vector2_downscale(X, determinant),
		vector2_downscale(Y, determinant));
}

/* ========================================================================= */
/* Properties                                                                */
/* ========================================================================= */

static inline real matrix2x2_get_determinant(Matrix2x2 m) {
	return m.m00 * m.m11 - m.m10 * m.m01;
}

static inline bool matrix2x2_is_orthonormal(Matrix2x2 m) {
	real xx = vector2_dot(m.x, m.x);
	real yy = vector2_dot(m.y, m.y);

	if (ABS(xx - 1.0) > MATRIX2X2_EPSILON ||
		ABS(yy - 1.0) > MATRIX2X2_EPSILON) {
		return false;
	}

	real xy = vector2_dot(m.x, m.y);

	if (ABS(xy) > MATRIX2X2_EPSILON) {
		return false;
	}

	return true;
}

static inline bool matrix2x2_is_equal(Matrix2x2 a, Matrix2x2 b, real epsilon) {
	return
		vector2_is_equal(a.x, b.x, epsilon) &&
		vector2_is_equal(a.y, b.y, epsilon);
}

#define Matrix2x2_equals matrix2x2_equals
static inline bool matrix2x2_equals(Matrix2x2 a, Matrix2x2 b) {
	return matrix2x2_is_equal(a, b, MATRIX2X2_EPSILON);
}

/* ========================================================================= */
/* Hashing                                                                   */
/* ========================================================================= */

static inline usize hash_matrix2x2(Matrix2x2 m) {
	return hash_usize_mix2(
		hash_vector2(m.x),
		hash_vector2(m.y));
}

#define Matrix2x2_hash matrix2x2_hash
static inline usize matrix2x2_hash(const void* m) {
	return hash_matrix2x2(*(const Matrix2x2*)m);
}

#endif /* MATH_MATRIX2X2_H */