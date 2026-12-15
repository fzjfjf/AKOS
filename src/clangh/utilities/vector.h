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
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		v->data = NULL;                                                                                                \
		v->size = 0;                                                                                                   \
		v->cap = 0;                                                                                                    \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_free(name *v)                                                                            \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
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
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (n <= v->cap)                                                                                               \
			return;                                                                                                    \
		if (n > ((size_t) -1) / sizeof(type))                                                                          \
			THROW(VEC_CAPACITY_OVERFLOW);                                                                              \
		type *p = v->data ? (type *) krealloc(v->data, n * sizeof(type)) : (type *) kmalloc(n * sizeof(type));         \
		if (!p)                                                                                                        \
			THROW(VEC_ALLOCATION_FAILED);                                                                              \
		v->data = p;                                                                                                   \
		v->cap = n;                                                                                                    \
	}                                                                                                                  \
                                                                                                                       \
	static inline bool name##_is_empty(const name *v)                                                                  \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		return v->size == 0;                                                                                           \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_clear(name *v)                                                                           \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		v->size = 0;                                                                                                   \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_push(name *v, type x)                                                                    \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (v->size == v->cap) {                                                                                       \
			size_t ncap = v->cap ? v->cap * 2 : VECTOR_INITIAL_CAP;                                                    \
			if (ncap < v->cap)                                                                                         \
				THROW(VEC_CAPACITY_OVERFLOW);                                                                          \
			name##_reserve(v, ncap);                                                                                   \
		}                                                                                                              \
		v->data[v->size++] = x;                                                                                        \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_pop(name *v, type *out)                                                                  \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (v->size == 0)                                                                                              \
			THROW(VEC_EMPTY);                                                                                          \
		v->size--;                                                                                                     \
		if (out)                                                                                                       \
			*out = v->data[v->size];                                                                                   \
	}                                                                                                                  \
                                                                                                                       \
	static inline type name##_at(const name *v, size_t i)                                                              \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (i >= v->size)                                                                                              \
			THROW(VEC_INVALID_INDEX);                                                                                  \
		return v->data[i];                                                                                             \
	}                                                                                                                  \
                                                                                                                       \
	static inline type *name##_atp(name *v, size_t i)                                                                  \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (i >= v->size)                                                                                              \
			THROW(VEC_INVALID_INDEX);                                                                                  \
		return &v->data[i];                                                                                            \
	}                                                                                                                  \
                                                                                                                       \
	static inline size_t name##_idx_of(const name *v, type x)                                                          \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		for (size_t i = 0; i < v->size; i++)                                                                           \
			if (v->data[i] == x)                                                                                       \
				return i;                                                                                              \
		THROW(VEC_NOT_FOUND);                                                                                          \
	}                                                                                                                  \
                                                                                                                       \
	static inline size_t name##_idx_of_comp(const name *v, type x, bool (*comparator)(const type *a, const type *b))   \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (!comparator)                                                                                               \
			THROW(VEC_INVALID_COMPARATOR);                                                                             \
		for (size_t i = 0; i < v->size; i++)                                                                           \
			if (comparator(&v->data[i], &x))                                                                           \
				return i;                                                                                              \
		THROW(VEC_NOT_FOUND);                                                                                          \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_insert(name *v, size_t idx, type x)                                                      \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (idx > v->size)                                                                                             \
			THROW(VEC_INVALID_INDEX);                                                                                  \
		name##_push(v, x);                                                                                             \
		for (size_t i = v->size - 1; i > idx; i--)                                                                     \
			v->data[i] = v->data[i - 1];                                                                               \
		v->data[idx] = x;                                                                                              \
	}                                                                                                                  \
                                                                                                                       \
	static inline void name##_remove(name *v, size_t idx, type *out)                                                   \
	{                                                                                                                  \
		if (!v)                                                                                                        \
			THROW(VEC_INVALID_REFERENCE);                                                                              \
		if (idx >= v->size)                                                                                            \
			THROW(VEC_INVALID_INDEX);                                                                                  \
		if (out)                                                                                                       \
			*out = v->data[idx];                                                                                       \
		for (size_t i = idx; i + 1 < v->size; i++)                                                                     \
			v->data[i] = v->data[i + 1];                                                                               \
		v->size--;                                                                                                     \
	}                                                                                                                  \
	static inline void name##_cleanup(void *v) { name##_free(v); }

#ifdef DEFINE_STD_VECTORS
typedef char* cstr;
DEFINE_VECTOR(int, vec_int);
DEFINE_VECTOR(char, vec_char);
DEFINE_VECTOR(cstr, vec_cstr);
DEFINE_VECTOR(double, vec_lf);
#endif
