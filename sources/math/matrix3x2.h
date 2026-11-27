#ifndef MATH_MATRIX3X2_H
#define MATH_MATRIX3X2_H

#include "matrix2x2.h"

#define MATRIX3X2_EPSILON \
	VECTOR2_EPSILON

typedef struct Matrix3x2 {
	union {
		struct { Vector2 x, y, o; };
		struct {
			Matrix2x2 basis;
			Vector2 origin;
		};
		struct {
			real m00, m01;
			real m10, m11;
			real m20, m21;
		};
		Vector2 columns[3];
		real elements[3][2];
		real components[6];
	};
} Matrix3x2;

/* ========================================================================= */
/* Creation                                                                  */
/* ========================================================================= */

static inline Matrix3x2 matrix3x2_zero(void) {
	Matrix3x2 m;
	m.x = vector2_zero();
	m.y = vector2_zero();
	m.o = vector2_zero();
	return m;
}

static inline
Matrix3x2 matrix3x2_from_columns(
	Vector2 x, Vector2 y, Vector2 o)
{
	Matrix3x2 m;
	m.x = x;
	m.y = y;
	m.o = o;
	return m;
}

static inline
Matrix3x2 matrix3x2_from_basis_and_origin(
	Matrix2x2 basis, Vector2 origin)
{
	Matrix3x2 m;
	m.basis = basis;
	m.origin = origin;
	return m;
}

static inline
Matrix3x2 matrix3x2_from_components(
	real m00, real m01,
	real m10, real m11,
	real m20, real m21)
{
	Matrix3x2 m;
	m.x = vector2_from_components(m00, m01);
	m.y = vector2_from_components(m10, m11);
	m.o = vector2_from_components(m20, m21);
	return m;
}

static inline Matrix3x2 matrix3x2_identity(void) {
	return matrix3x2_from_columns(
		vector2_from_components(1.0, 0.0),
		vector2_from_components(0.0, 1.0),
		vector2_from_components(0.0, 0.0));
}

/* ========================================================================= */
/* Operators                                                                 */
/* ========================================================================= */

static inline Vector2 matrix3x2_multiply_vector2(Matrix3x2 a, Vector2 b) {
	return vector2_add(matrix2x2_multiply_vector2(a.basis, b), a.origin);
}

static inline Matrix3x2 matrix3x2_multiply(Matrix3x2 a, Matrix3x2 b) {
	return matrix3x2_from_basis_and_origin(
		matrix2x2_multiply(a.basis, b.basis),
		matrix3x2_multiply_vector2(a, b.origin));
}

/* ========================================================================= */
/* Methods                                                                   */
/* ========================================================================= */

static inline Matrix3x2 matrix3x2_orthonormalize(Matrix3x2 m) {
	return matrix3x2_from_basis_and_origin(
		matrix2x2_orthonormalize(m.basis),
		m.origin);
}

static inline Matrix3x2 matrix3x2_affine_inverse(Matrix3x2 m) {
	Matrix2x2 basis = matrix2x2_inverse(m.basis);
	return matrix3x2_from_basis_and_origin(basis,
		matrix2x2_multiply_vector2(basis,
			vector2_scale(m.origin, -1.0)));
}

static inline Matrix3x2 matrix3x2_inverse(Matrix3x2 m) {
	Matrix2x2 basis = matrix2x2_transpose(m.basis);
	return matrix3x2_from_basis_and_origin(basis,
		matrix2x2_multiply_vector2(basis,
			vector2_scale(m.origin, -1.0)));
}

/* ========================================================================= */
/* Properties                                                                */
/* ========================================================================= */

static inline bool matrix3x2_is_orthonormal(Matrix3x2 m) {
	return matrix2x2_is_orthonormal(m.basis);
}

static inline bool matrix3x2_is_equal(Matrix3x2 a, Matrix3x2 b, real epsilon) {
	return
		matrix2x2_is_equal(a.basis, b.basis, epsilon) &&
		vector2_is_equal(a.origin, b.origin, epsilon);
}

#define Matrix3x2_equals matrix3x2_equals
static inline bool matrix3x2_equals(Matrix3x2 a, Matrix3x2 b) {
	return matrix3x2_is_equal(a, b, MATRIX3X2_EPSILON);
}

/* ========================================================================= */
/* Hashing                                                                   */
/* ========================================================================= */

static inline usize hash_matrix3x2(Matrix3x2 m) {
	return hash_usize_mix3(
		hash_vector2(m.x),
		hash_vector2(m.y),
		hash_vector2(m.o));
}

#define Matrix3x2_hash matrix3x2_hash
static inline usize matrix3x2_hash(const void* m) {
	return hash_matrix3x2(*(const Matrix3x2*)m);
}

#endif /* MATH_MATRIX3X2_H */