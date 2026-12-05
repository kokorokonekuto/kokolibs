/* Dynamic C string. */

#ifndef TINY_STR_H
# define TINY_STR_H

typedef struct tiny_str {
	char *ptr;
        size_t pre_alloc_len;
        size_t pre_alloc_chunk;
	size_t total_len;
} Tiny_Str;

/* This way, if we just want to keep tiny_str in a single source file,
   compiler can inline many of the functions. */
#ifndef TINY_STR
# ifdef TINY_STR_STATIC
#  define TINY_STR    static
# else
#  define TINY_STR    extern
# endif
#endif

/* Initialize tiny_str. */
TINY_STR void tiny_str_do_init(struct tiny_str *tstr);
/* Push a new data at the end. */
TINY_STR void tiny_str_do_push(struct tiny_str *tstr, const char *data,
			       size_t nlen);
/* Check whether two different tiny_str structure contains
   similar data or not. */
TINY_STR int tiny_str_do_eq(const struct tiny_str *left,
			    const struct tiny_str *right);
/* Deallocate the holding pointer. */ 
TINY_STR void tiny_str_do_free(struct tiny_str *tstr);
/* Erase trailling spaces from the beginning of a string. */
TINY_STR void tiny_str_do_erase_begin(struct tiny_str *tstr);
/* Erase trailling spaces from the end of a string. */
TINY_STR void tiny_str_do_erase_end(struct tiny_str *tstr);
/* Erase trailling spaces from both sides, front and back. */
TINY_STR void tiny_str_do_erase(struct tiny_str *tstr);
/* Erase trailling characters from the beginning with a predicate. */
TINY_STR void tiny_str_do_erase_begin_pred(struct tiny_str *tstr,
					   int (*pred)(int c));
/* Erase trailling characters from the end with a predicate. */
TINY_STR void tiny_str_do_erase_end_pred(struct tiny_str *tstr,
					 int (*pred)(int c));
/* Erase trailling characters from both sides with a predicate. */
TINY_STR void tiny_str_do_erase_pred(struct tiny_str *tstr,
				     int (*pred)(int c));
/* Check whether or not the haystack starts with the provided needle. */
TINY_STR int tiny_str_do_starts_with(const struct tiny_str *tstr,
				     const char *needle);
/* Check whether or not the haystack ends with the provided needle. */
TINY_STR int tiny_str_do_ends_with(const struct tiny_str *tstr,
				   const char *needle);
/* Initialize the tiny_str structure from a given source. */
TINY_STR void tiny_str_do_init_from(struct tiny_str *tstr, const char *src,
				    size_t len);
/* Find the position of a needle from the haystack (ptr). */
TINY_STR ssize_t tiny_str_do_find(const struct tiny_str *tstr,
				  const char *needle);
/* Find the position of character from the haystack. */
TINY_STR ssize_t tiny_str_do_find_single_char(const struct tiny_str *tstr,
					      const char needle);

/* These are just macros that create "short" aliases. */
#ifdef TINY_STR_SMALL_PREFIX
# ifndef tinystr_init
#  define tinystr_init(tstr)			\
 	tiny_str_do_init(tstr)
# endif
# ifndef tinystr_push
#  define tinystr_push(tstr, data)		\
	tiny_str_do_push(tstr, data)
# endif
# ifndef tinystr_eq
#  define tinystr_eq(left, right)		\
	tiny_str_do_eq(left, right)
# endif
# ifndef tinystr_free
#  define tinystr_free(tstr)			\
	tiny_str_do_free(tstr)
# endif
# ifndef tinystr_erase_begin
#  define tinystr_erase_begin(tstr)		\
	tiny_str_do_erase_begin(tstr)
# endif
# ifndef tinystr_erase_end
#  define tinystr_erase_end(tstr)		\
	tiny_str_do_erase_end(tstr)
# endif
# ifndef tinystr_erase
#  define tinystr_erase(tstr)			\
	tiny_str_do_erase(tstr)
# endif
# ifndef tinystr_erase_begin_pred
#  define tinystr_erase_begin_pred(tstr)	\
	tiny_str_do_erase_begin_pred(tstr)
# endif
# ifndef tinystr_erase_end_pred
#  define tinystr_erase_end_pred(tstr)		\
	tiny_str_do_erase_end_pred(tstr)
# endif
# ifndef tinystr_erase_pred
#  define tinystr_erase_pred(tstr)		\
	tiny_str_do_erase_pred(tstr)
# endif
# ifndef tinystr_starts_with
#  define tinystr_starts_with(tstr, needle)	\
	tiny_str_do_starts_with(tstr, needle)
# endif
# ifndef tinystr_ends_with
#  define tinystr_ends_with(tstr, needle)	\
	tiny_str_do_ends_with(tstr, needle)
# endif
# ifndef tinystr_init_from
#  define tinystr_init_from(tstr, src, len)	\
	tiny_str_do_init_from(tstr, src, len)
# endif
# ifndef tinystr_find
#  define tinystr_do_find(tstr, needle)		\
	tiny_str_do_find(tstr, needle)
# endif
# ifndef tinystr_find_char
#  define tinystr_find_char(tstr, needle)	\
	tiny_str_do_find_single_char(tstr, needle)
# endif
#endif

#if defined (TINY_STR_IMPL)
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

TINY_STR void tiny_str_do_init(struct tiny_str *tstr)
{
	tstr->ptr = NULL;
	tstr->total_len = 0;
        tstr->pre_alloc_len = 0;
	tstr->pre_alloc_chunk = 2;
}
	
TINY_STR void tiny_str_do_push(struct tiny_str *tstr, const char *data,
			       size_t nlen)
{
	size_t alloc_len;

	if (tstr->pre_alloc_len >= nlen)
		tstr->pre_alloc_len -= nlen;

	alloc_len = (nlen + tstr->total_len + 1);
	if (tstr->pre_alloc_len <= alloc_len) {
		tstr->pre_alloc_len = alloc_len * tstr->pre_alloc_chunk;
		if ((tstr->ptr = realloc(tstr->ptr, tstr->pre_alloc_len)) == NULL)
			abort();
	}
	memcpy(tstr->ptr + tstr->total_len, data, nlen);
	tstr->ptr[tstr->total_len + nlen] = '\0';
	tstr->total_len += nlen;
}

TINY_STR int tiny_str_do_eq(const struct tiny_str *left,
			    const struct tiny_str *right)
{
        if (left->total_len != right->total_len)
		return (0);
        return (memcmp(left->ptr, right->ptr, left->total_len) == 0);
}

TINY_STR void tiny_str_do_free(struct tiny_str *tstr)
{
	free(tstr->ptr);
        tstr->ptr = NULL;
	tstr->total_len = 0;
        tstr->pre_alloc_len = 0;
}

TINY_STR void tiny_str_do_erase_begin(struct tiny_str *tstr)
{
	size_t i, j;

	for (i = 0; isspace((unsigned char)tstr->ptr[i]); i++)
		;
	if (i == 0)
		return;
	/* Skip the number of bytes that we'll erase */
	tstr->total_len -= i;
	for (j = 0; (tstr->ptr[j] = tstr->ptr[i]); j++, i++)
		;
}

/* It doesn't erase trailling spaces at all, instead it just
   subtracts it from the total_len, so if you index past total_len,
   you can still access the trailling spaces, until they get over-
   written by the next push. */
TINY_STR void tiny_str_do_erase_end(struct tiny_str *tstr)
{
	size_t prev_total_len;

	if ((prev_total_len = tstr->total_len) == 0)
		return;
        while (isspace((unsigned char)tstr->ptr[--prev_total_len]))
	        ;

        tstr->total_len = prev_total_len + 1;
	tstr->ptr[prev_total_len + 1] = '\0';
}

TINY_STR void tiny_str_do_erase(struct tiny_str *tstr)
{
	tiny_str_do_erase_begin(tstr);
	tiny_str_do_erase_end(tstr);
}

TINY_STR int tiny_str_do_starts_with(const struct tiny_str *tstr, const char *needle)
{
	char *p, *k;

	p = tstr->ptr;
	k = (char *)needle;
        while (*k != '\0') {
		if (*p++ != *k++)
			return (0);
        }
        return (1);
}

TINY_STR int tiny_str_do_ends_with(const struct tiny_str *tstr, const char *needle)
{
	size_t len;

	len = strlen(needle);
	if (len == 0)
		return (1);
	if (len == tstr->total_len) {
		if (memcmp(tstr->ptr, needle, len) == 0)
			return (1);
	}
	return (memcmp(tstr->ptr + tstr->total_len - len,
		       needle, len) == 0);
}

TINY_STR void tiny_str_do_init_from(struct tiny_str *tstr, const char *src,
				    size_t len)
{
	/* Initializing 2 or more times would cause the previous pointer to
	   be lost, which will cause a memory leak. */
	if ((tstr->ptr = calloc(len + 1, sizeof(char))) == NULL)
	        abort();
	tstr->pre_alloc_len = 0;
	tstr->pre_alloc_chunk = 2;
	tstr->total_len = len;
        memcpy(tstr->ptr, src, len);
}

TINY_STR ssize_t tiny_str_do_find(const struct tiny_str *tstr,
				  const char *needle)
{
	char *p, *str;

	p = tstr->ptr;
	if ((str = strstr(tstr->ptr, needle)) == NULL)
		return (-1);	
	return ((ssize_t)(str - p));
}

TINY_STR ssize_t tiny_str_do_find_single_char(const struct tiny_str *tstr,
					      const char needle)
{
	char *p, *str;

	p = tstr->ptr;
	if ((str = strchr(tstr->ptr, (unsigned char)needle)) == NULL)
		return (-1);
	return ((ssize_t)(str - p));
}

TINY_STR void tiny_str_do_erase_begin_pred(struct tiny_str *tstr,
					   int (*pred)(int c))
{
        size_t i, j;

	for (i = 0; pred((unsigned char)tstr->ptr[i]); i++)
		;
	if (i == 0)
		return;

	for (j = 0; (tstr->ptr[j] = tstr->ptr[i]); j++, i++)
		;
}

TINY_STR void tiny_str_do_erase_end_pred(struct tiny_str *tstr,
					 int (*pred)(int c))
{
	size_t new_len;

	if ((new_len = tstr->total_len) == 0)
		return;

        while (pred(tstr->ptr[--new_len]))
		;
	tstr->total_len = new_len + 1;
	tstr->ptr[tstr->total_len] = '\0';
}

TINY_STR void tiny_str_do_erase_pred(struct tiny_str *tstr,
				     int (*pred)(int c))
{
	tiny_str_do_erase_begin_pred(tstr, pred);
	tiny_str_do_erase_end_pred(tstr, pred);
}

#endif /* TINY_STR_IMPL */

#endif /* TINY_STR_H */
