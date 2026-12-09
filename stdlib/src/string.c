#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <bea/runtime.h>

#define StringClass std__string__String____class
extern Class StringClass;

extern Object *std__string__String____new0(void);

/* custom string destructor */
static void dtor(String *string) {

	if (string->mode == StringModeRW)
		free(string->pointer);
	string->pointer = NULL;
}

/* create string object from literal */
extern Object *__std__string__newconst(uint8_t *literal) {

	String *string = (String *)std__string__String____new0();
	string->_base.refcnt++;

	string->mode = StringModeRead;
	string->pointer = literal;
	string->length = (uint64_t)strlen((const char *)literal);

	return (Object *)string;
}

/* initialize string object */
extern Object *std__string__String__init____0(Object *object) {

	object->class->destructor = (ObjectDestructor)dtor;
	return NULL; /* std::none::None */
}

/* add strings */
extern Object *std__string__String____c487e75a__add__0(Object *object, Object *other) {

	String *a = (String *)object->root;
	String *b = (String *)__std__cast(other, 0x302a11e5);

	if (!b) return NULL;

	const uint8_t *str_a = a->pointer;
	const uint8_t *str_b = b->pointer;

	/* concatenate strings */
	uint64_t length = a->length + b->length;

	uint8_t *str_c = (uint8_t *)malloc(length + 1);

	memcpy(str_c, str_a, a->length);
	memcpy(str_c+a->length, str_b, b->length);

	str_c[length] = 0;

	__std__delete((Object *)a);
	__std__delete((Object *)b);

	/* create new string object */
	Object *c = __std__string__newconst(str_c);
	((String *)c)->mode = StringModeRW;
	c->refcnt = 0;

	return __std__cast(c, 0xc487e75a);
}

/* get truthiness of string */
extern Boolean std__string__String____cc7dddf5__isTrue__0(Object *object) {

	Boolean value = ((String *)object->root)->length > 0;
	__std__delete(object);

	return value;
}

/* get value from string */
extern Any *std__string__String____75154109__get__0(
	Any *__return, Object *object, Any *key__param
) {
	String *string = (String *)object->root;

	__return->type = BaseTypeU8;
	__return->value = 0;

	Int key = *(Int *)&key__param->value;
	if (key < 0 || key >= (Int)string->length)
		__std__panic(
			"Out of bounds string access "
			"(Index %lld, Range 0-%llu)",
			key, string->length
		);
	if (string->pointer)
		*(uint8_t *)&__return->value = string->pointer[key];
	__std__delete(object);
	return __return;
}

/* get next character from iterator */
extern Any *std__string__StringIterator____5cfa6647__next__0(
	Any *__return, Object *object
) {
	StringIterator *iterator = (StringIterator *)object->root;
	String *string = iterator->string;

	__return->type = BaseTypeU32;
	__return->value = 0;

	if (!string->pointer ||
	    !string->pointer[iterator->position]) {

		__std__delete(object);
		return __return;
	}
	wchar_t wc = 0;
	int bytes = mbtowc(
		&wc,
		string->pointer+iterator->position,
		MB_LEN_MAX
	);
	if (bytes >= 1) iterator->position += (Int)bytes;

	__return->value = (uint32_t)wc;
	__std__delete(object);

	return __return;
}

/* check if we are at end of iterator */
extern Boolean std__string__StringIterator____5cfa6647__isAtEnd__0(
	Object *object
) {
	StringIterator *iterator = (StringIterator *)object->root;
	String *string = iterator->string;

	Boolean value =
		!string->pointer ||
		!string->pointer[iterator->position];

	__std__delete(object);
	return value;
}

/* get next byte from iterator */
extern Any *std__string__ByteIterator____348c357e__next__0(
	Any *__return, Object *object
) {
	StringIterator *iterator = (StringIterator *)object->root;
	String *string = iterator->string;

	__return->type = BaseTypeU32;
	__return->value = 0;

	if (!string->pointer ||
	    !string->pointer[iterator->position]) {

		__std__delete(object);
		return __return;
	}
	*(uint8_t *)&__return->value =
		string->pointer[iterator->position++];
	__std__delete(object);

	return __return;
}

/* check if we are at end of iterator */
extern Boolean std__string__ByteIterator____348c357e__isAtEnd__0(
	Object *object
) {
	StringIterator *iterator = (StringIterator *)object->root;
	String *string = iterator->string;

	Boolean value =
		!string->pointer ||
		!string->pointer[iterator->position];

	__std__delete(object);
	return value;
}
