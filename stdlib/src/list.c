#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bea/runtime.h>

#define ListClass std__list__List____class
extern Class ListClass;

static size_t data_type_sizes[BaseTypeCount] = {
	0, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 8, 8, 16
};

/* custom list destructor */
static void dtor(List *list) {

	if (list->dataType == BaseTypeObject) {

		for (size_t i = 0; i < list->length; i++)
			__std__decref(*((Object **)list->pointer + i));
	}
	if (list->pointer)
		free(list->pointer);
	list->pointer = NULL;
}

/* initialize list */
extern Object *std__list__List__init____0(
	Object *object
) {
	ListClass.destructor = (ObjectDestructor)dtor;
	return NULL; /* std::none::None */
}

/* add item to list */
extern Object *std__list__List__add____0(
	Object *object, Any *item
) {
	List *list = (List *)object->root;

	if (!list->dataType)
		list->dataType = item->type;
	size_t size = data_type_sizes[list->dataType];

	if (!list->pointer) {

		list->capacity = 8;
		list->pointer = malloc(list->capacity * size);
	}
	else if (list->length >= list->capacity) {

		list->capacity *= 2;
		list->pointer = realloc(
			list->pointer,
			list->capacity * size
		);
	}
	void *pointer = list->pointer + (list->length++) * size;

	if (list->dataType == BaseTypeObject) {

		__std__incref(*(Object **)&item->value);
		__std__decref(*(Object **)pointer);
	}
	switch (size) {
		case 1:
			*(uint8_t *)pointer = *(uint8_t *)&item->value;
			break;
		case 2:
			*(uint16_t *)pointer = *(uint16_t *)&item->value;
			break;
		case 4:
			*(uint32_t *)pointer = *(uint32_t *)&item->value;
			break;
		case 8:
			*(uint64_t *)pointer = *(uint64_t *)&item->value;
			break;
	}
	__std__delete(object);
	return NULL; /* std::none::None */
}

/* get item from list */
extern Any *std__list__List____9029f9bc__get__0(
	Any *__return, Object *object, Any *key__param
) {
	List *list = (List *)object->root;

	Int key = *(Int *)&key__param->value;
	if (key < 0 || key >= (Int)list->length)
		__std__panic("Out of bounds list access");

	__return->type = list->dataType;
	switch (data_type_sizes[list->dataType]) {
		case 1:
			*(uint8_t *)&__return->value =
				*((uint8_t *)list->pointer + key);
			break;
		case 2:
			*(uint16_t *)&__return->value =
				*((uint16_t *)list->pointer + key);
			break;
		case 4:
			*(uint32_t *)&__return->value =
				*((uint32_t *)list->pointer + key);
			break;
		case 8:
			*(uint64_t *)&__return->value =
				*((uint64_t *)list->pointer + key);
			break;
	}
	__std__delete(object);
	return __return;
}

/* set value in list */
extern Any *std__list__List____9029f9bc__set__0(
	Any *__return, Object *object, Any *key__param, Any *value
) {
	List *list = (List *)object->root;
	size_t size = data_type_sizes[list->dataType];

	Int key = *(Int *)&key__param->value;
	if (key < 0 || key >= (Int)list->length)
		__std__panic("Out of bounds list access");

	if (list->dataType == BaseTypeObject) {

		__std__incref(*(Object **)&value->value);
		__std__decref(*((Object **)list->pointer + key));
	}
	switch (size) {
		case 1:
			*((uint8_t *)list->pointer + key) =
				*(uint8_t *)&value->value;
			break;
		case 2:
			*((uint16_t *)list->pointer + key) =
				*(uint16_t *)&value->value;
			break;
		case 4:
			*((uint32_t *)list->pointer + key) =
				*(uint32_t *)&value->value;
			break;
		case 8:
			*((uint64_t *)list->pointer + key) =
				*(uint64_t *)&value->value;
			break;
	}
	*__return = *value;

	__std__delete(object);
	return __return;
}
