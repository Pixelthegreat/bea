#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <bea/runtime.h>

#define ArrayClass std__array__Array____class
extern Class ArrayClass;

/* write string data to stream */
extern Int std__io__Stream__write____0(
	Object *object, Object *arrayObject, Int count
);

extern Int std__io__Stream__write____1(
	Object *object, Object *stringObject
) {
	String *string = (String *)stringObject->root;

	/* make dummy array to read from */
	Array array = {
		._base = {
			.root = &array._base,
			.class = &ArrayClass,
			.vtable = ArrayClass.interfaces[0],
			.refcnt = 1
		},
		.size = string->length,
		.pointer = string->pointer,
		.dataType = BaseTypeU8,
	};
	Int result = std__io__Stream__write____0(
		object, &array._base, (Int)string->length
	);
	__std__delete(stringObject);
	return result;
}

/* custom file destructor */
extern void file_dtor(File *file) {

	if (file->fp) fclose(file->fp);
	file->fp = NULL;

	__std__decref(file->error);
	file->error = NULL;
}

/* initialize file */
extern Object *__std__string__newconst(
	const char *value
);

extern Object *std__result__Error____new0(
	Object *message
);

static void initFile(File *file, const char *path, const char *mode) {

	file->fp = fopen(path, mode);
	if (!file->fp) {

		Object *errorMessage = __std__string__newconst(
			strerror(errno)
		);
		__std__decrefSafe(errorMessage);

		file->error = __std__incref(std__result__Error____new0(
			errorMessage
		));
	}
}

/* initialize file reader */
extern Object *std__io__FileReader__init____0(
	Object *object, Object *pathObject
) {
	File *file = (File *)object->root;
	object->class->destructor = (ObjectDestructor)file_dtor;

	if (pathObject) {

		String *pathString = (String *)pathObject->root;

		const char *path = (const char *)pathString->pointer;
		initFile(file, path, "rb");
	}
	__std__delete(object);
	__std__delete(pathObject);

	return NULL; /* std::none::None */
}

/* check if reader has error */
extern Boolean std__io__FileReader__hasError____0(
	Object *object
) {
	File *file = (File *)object->root;

	Boolean value = !!file->error;

	__std__delete(object);
	return value;
}

/* read from file */
extern Int std__io__FileReader__read____0(
	Object *object, Object *arrayObject, Int count
) {
	File *file = (File *)object->root;
	Array *array = (Array *)arrayObject->root;

	if (count > array->size)
		__std__panic("Out of bounds array access");
	if (!file->fp)
		__std__panic("Attempt to read from broken reader");

	if (!array->pointer) {

		array->dataType = BaseTypeU8;

		array->pointer = malloc(array->size);
		memset(array->pointer, 0, array->size);
	}
	Int result = (Int)fread(
		array->pointer, 1,
		(size_t)count, file->fp
	);
	__std__delete(object);
	__std__delete(arrayObject);

	return result;
}

/* check if reader is at end */
extern Boolean std__io__FileReader__isAtEnd____0(
	Object *object
) {
	File *file = (File *)object->root;

	Boolean value = file->fp? feof(file->fp) != 0: true;

	__std__delete(object);
	return value;
}

/* close file reader */
extern Object *std__io__FileReader__close____0(
	Object *object
) {
	File *file = (File *)object->root;

	if (!file->fp)
		__std__panic("Attempt to close broken reader");
	fclose(file->fp);
	file->fp = NULL;

	__std__delete(object);
	return NULL; /* std::none::None */
}

/* initialize file writer */
extern Object *std__io__FileWriter__init____0(
	Object *object, Object *pathObject
) {
	File *file = (File *)object->root;
	object->class->destructor = (ObjectDestructor)file_dtor;

	if (pathObject) {

		String *pathString = (String *)pathObject->root;

		const char *path = (const char *)pathString->pointer;
		initFile(file, path, "wb");
	}
	__std__delete(object);
	__std__delete(pathObject);

	return NULL; /* std::none::None */
}

/* check if writer has error */
extern Boolean std__io__FileWriter__hasError____0(
	Object *object
) {
	File *file = (File *)object->root;

	Boolean value = !!file->error;

	__std__delete(object);
	return value;
}

/* write to file */
extern Int std__io__FileWriter__write____0(
	Object *object, Object *arrayObject, Int count
) {
	File *file = (File *)object->root;
	Array *array = (Array *)arrayObject->root;

	if (count > array->size)
		__std__panic("Out of bounds array access");
	if (!file->fp)
		__std__panic("Attempt to write to broken writer");

	if (!array->pointer) {

		array->dataType = BaseTypeU8;

		array->pointer = malloc(array->size);
		memset(array->pointer, 0, array->size);
	}
	Int result = (Int)fwrite(
		array->pointer, 1,
		(size_t)count, file->fp
	);
	__std__delete(object);
	__std__delete(arrayObject);

	return result;
}

/* close file writer */
extern Object *std__io__FileWriter__close____0(
	Object *object
) {
	File *file = (File *)object->root;

	if (!file->fp)
		__std__panic("Attempt to close broken writer");
	fclose(file->fp);
	file->fp = NULL;

	__std__delete(object);
	return NULL; /* std::none::None */
}

/* get system file */
extern Object *std__io__FileReader____new0(
	Object *pathObject
);
extern Object *std__io__FileWriter____new0(
	Object *pathObject
);

extern Object *std__io__getSystemFile____0(
	Int id
) {
	File *file = NULL;
	switch (id) {
		case 0:
			file = (File *)std__io__FileReader____new0(NULL);
			break;
		case 1:
		case 2:
			file = (File *)std__io__FileWriter____new0(NULL);
			break;
	}
	if (!file) __std__panic("Invalid system file ID %lld", id);

	switch (id) {
		case 0: file->fp = stdin; break;
		case 1: file->fp = stdout; break;
		case 2: file->fp = stderr; break;
	}
	file->_base.refcnt++;
	return __std__cast(&file->_base, 0xf081f2e9);
}
