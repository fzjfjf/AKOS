
#pragma once

#include <exceptions.h>
#include <kstdlib.h>

#define VECTOR_INITIAL_CAP 8

#define __VEC_VER_2_0

#define DEFINE_VECTOR(type, name)                                                                                      \
	typedef struct {                                                                                                   \
		type *data;                                                                                                    \
		size_t size;                                                                                                   \
		size_t cap;                                                                                                    \
	} name;                                                                                                            \
                                                                                                                       \
	static inline void name##_init(name *v)                                                                            \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		v->data = NULL;                                                                                                \
		v->size = 0;                                                                                                   \
		v->cap = 0;                                                                                                    \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_free(name *v)                                                                            \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (v->data)                                                                                                   \
			kfree(v->data);                                                                                            \
		v->data = NULL;                                                                                                \
		v->size = 0;                                                                                                   \
		v->cap = 0;                                                                                                    \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_reserve(name *v, size_t n)                                                               \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (n <= v->cap)                                                                                               \
			return;                                                                                                    \
		if (n > ((size_t) -1) / sizeof(type))                                                                          \
			THROW((ErrorInfo) {.code = VEC_CAPACITY_OVERFLOW,                                                          \
							   .msg = get_err_msg(VEC_CAPACITY_OVERFLOW),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		type *p = v->data ? (type *) krealloc_s(v->data, n * sizeof(type)) : (type *) kmalloc_s(n * sizeof(type));     \
		v->data = p;                                                                                                   \
		v->cap = n;                                                                                                    \
	}                                                                                                                  \
                                                                                                                       \
	static inline bool name##_is_empty(const name *v)                                                                  \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		return v->size == 0;                                                                                           \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_clear(name *v)                                                                           \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		v->size = 0;                                                                                                   \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_push(name *v, type x)                                                                    \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (v->size == v->cap) {                                                                                       \
			size_t ncap = v->cap ? v->cap * 2 : VECTOR_INITIAL_CAP;                                                    \
			if (ncap < v->cap)                                                                                         \
				THROW((ErrorInfo) {.code = VEC_CAPACITY_OVERFLOW,                                                      \
								   .msg = get_err_msg(VEC_CAPACITY_OVERFLOW),                                          \
								   .line = __LINE__,                                                                   \
								   .fn = __func__});                                                                   \
			name##_reserve(v, ncap);                                                                                   \
		}                                                                                                              \
		v->data[v->size++] = x;                                                                                        \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_pop(name *v, type *out)                                                                  \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (v->size == 0)                                                                                              \
			THROW((ErrorInfo) {.code = VEC_EMPTY, .msg = get_err_msg(VEC_EMPTY), .line = __LINE__, .fn = __func__});   \
		v->size--;                                                                                                     \
		if (out)                                                                                                       \
			*out = v->data[v->size];                                                                                   \
	}                                                                                                                  \
                                                                                                                       \
	static inline type name##_at(const name *v, size_t i)                                                              \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (i >= v->size)                                                                                              \
			THROW((ErrorInfo) {.code = VEC_INVALID_INDEX,                                                              \
							   .msg = get_err_msg(VEC_INVALID_INDEX),                                                  \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		return v->data[i];                                                                                             \
	}                                                                                                                  \
                                                                                                                       \
	static inline type *name##_atp(name *v, size_t i)                                                                  \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (i >= v->size)                                                                                              \
			THROW((ErrorInfo) {.code = VEC_INVALID_INDEX,                                                              \
							   .msg = get_err_msg(VEC_INVALID_INDEX),                                                  \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		return &v->data[i];                                                                                            \
	}                                                                                                                  \
                                                                                                                       \
	static inline size_t name##_idx_of(const name *v, type x)                                                          \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		for (size_t i = 0; i < v->size; i++)                                                                           \
			if (v->data[i] == x)                                                                                       \
				return i;                                                                                              \
		THROW((ErrorInfo) {                                                                                            \
				.code = VEC_NOT_FOUND, .msg = get_err_msg(VEC_NOT_FOUND), .line = __LINE__, .fn = __func__});          \
	}                                                                                                                  \
                                                                                                                       \
	static inline size_t name##_idx_of_comp(const name *v, type x, bool (*comparator)(const type *a, const type *b))   \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (!comparator)                                                                                               \
			THROW((ErrorInfo) {.code = VEC_INVALID_COMPARATOR,                                                         \
							   .msg = get_err_msg(VEC_INVALID_COMPARATOR),                                             \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		for (size_t i = 0; i < v->size; i++)                                                                           \
			if (comparator(&v->data[i], &x))                                                                           \
				return i;                                                                                              \
		THROW((ErrorInfo) {                                                                                            \
				.code = VEC_NOT_FOUND, .msg = get_err_msg(VEC_NOT_FOUND), .line = __LINE__, .fn = __func__});          \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_insert(name *v, size_t idx, type x)                                                      \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (idx > v->size)                                                                                             \
			THROW((ErrorInfo) {.code = VEC_INVALID_INDEX,                                                              \
							   .msg = get_err_msg(VEC_INVALID_INDEX),                                                  \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		name##_push(v, x);                                                                                             \
		for (size_t i = v->size - 1; i > idx; i--)                                                                     \
			v->data[i] = v->data[i - 1];                                                                               \
		v->data[idx] = x;                                                                                              \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_remove(name *v, size_t idx, type *out)                                                   \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW((ErrorInfo) {.code = VEC_INVALID_REFERENCE,                                                          \
							   .msg = get_err_msg(VEC_INVALID_REFERENCE),                                              \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (idx >= v->size)                                                                                            \
			THROW((ErrorInfo) {.code = VEC_INVALID_INDEX,                                                              \
							   .msg = get_err_msg(VEC_INVALID_INDEX),                                                  \
							   .line = __LINE__,                                                                       \
							   .fn = __func__});                                                                       \
		if (out)                                                                                                       \
			*out = v->data[idx];                                                                                       \
		for (size_t i = idx; i + 1 < v->size; i++)                                                                     \
			v->data[i] = v->data[i + 1];                                                                               \
		v->size--;                                                                                                     \
	}                                                                                                                  \
	static inline void name##_cleanup(void *v) { name##_free(v); }

#ifdef DEFINE_STD_VECTORS
DEFINE_VECTOR(int, vec_int);
DEFINE_VECTOR(char, vec_char);
DEFINE_VECTOR(char *, vec_cstr);
DEFINE_VECTOR(double, vec_lf);
#endif
