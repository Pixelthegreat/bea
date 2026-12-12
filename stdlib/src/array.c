#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bea/runtime.h>

#define ArrayClass std__array__Array____class
extern Class ArrayClass;

static size_t data_type_sizes[BaseTypeCount] = {
	0, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 8, 8, 16
};

/* custom array destructor */
static void dtor(Array *array) {

	if (array->dataType == BaseTypeObject) {

		for (size_t i = 0; i < array->size; i++)
			__std__decref(*((Object **)array->pointer + i));
	}
	if (array->pointer)
		free(array->pointer);
	array->pointer = NULL;
}

/* initialize array */
extern Object *std__array__Array__init____0(
	Object *object, Int size
) {
	ArrayClass.destructor = (ObjectDestructor)dtor;

	Array *array = (Array *)object->root;
	array->size = (uint64_t)size;

	return NULL; /* std::none::None */
}

/* get value from array */
extern Any *std__array__Array____9029f9bc__get__0(
	Any *__return, Object *object, Any *key__param
) {
	Array *array = (Array *)object->root;

	Int key = *(Int *)&key__param->value;
	if (key < 0 || key >= (Int)array->size)
		__std__panic("Out of bounds array access");

	else if (!array->pointer || !array->dataType) {

		__return->type = 0;
		__return->value = 0;
		__std__delete(object);
		return __return;
	}
	__return->type = array->dataType;
	switch (data_type_sizes[array->dataType]) {
		case 1:
			*(uint8_t *)&__return->value =
				*((uint8_t *)array->pointer + key);
			break;
		case 2:
			*(uint16_t *)&__return->value =
				*((uint16_t *)array->pointer + key);
			break;
		case 4:
			*(uint32_t *)&__return->value =
				*((uint32_t *)array->pointer + key);
			break;
		case 8:
			*(uint64_t *)&__return->value =
				*((uint64_t *)array->pointer + key);
			break;
	}
	__std__delete(object);
	return __return;
}

/* set value in array */
extern Any *std__array__Array____9029f9bc__set__0(
	Any *__return, Object *object, Any *key__param, Any *value
) {
	Array *array = (Array *)object->root;

	Int key = *(Int *)&key__param->value;
	if (key < 0 || key >= (Int)array->size)
		__std__panic("Out of bounds array access");

	if (!array->dataType)
		array->dataType = value->type;
	size_t size = data_type_sizes[array->dataType];

	if (!array->pointer) {

		array->pointer = malloc(array->size * size);
		memset(array->pointer, 0, array->size * size);
	}
	if (array->dataType == BaseTypeObject) {

		__std__incref(*(Object **)&value->value);
		__std__decref(*((Object **)array->pointer + key));
	}
	switch (size) {
		case 1:
			*((uint8_t *)array->pointer + key) =
				*(uint8_t *)&value->value;
			break;
		case 2:
			*((uint16_t *)array->pointer + key) =
				*(uint16_t *)&value->value;
			break;
		case 4:
			*((uint32_t *)array->pointer + key) =
				*(uint32_t *)&value->value;
			break;
		case 8:
			*((uint64_t *)array->pointer + key) =
				*(uint64_t *)&value->value;
			break;
	}
	*__return = *value;

	__std__delete(object);
	return __return;
}
