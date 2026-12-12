#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bea/runtime.h>

#define MapClass std__map__Map____class
extern Class MapClass;

/* grow map capacity */
static MapEntry *createEntry(
	Map *map,
	uint32_t hash,
	Boolean regrow
);

static void growMap(Map *map) {

	MapEntry *oldEntries = map->entries;
	size_t oldCapacity = map->capacity;

	if (!map->capacity)
		map->capacity = 16;
	else
		map->capacity *= 2;
	map->count = 0;
	map->loadFactor = (map->capacity >> 3) * 5;

	size_t size = sizeof(MapEntry) * map->capacity;

	map->entries = (MapEntry *)malloc(size);
	memset(map->entries, 0, size);

	/* copy old entries */
	if (!oldEntries) return;

	for (size_t i = 0; i < oldCapacity; i++) {

		MapEntry *old = oldEntries+i;
		MapEntry *new = createEntry(
			map, old->hash, false
		);
		new->key = old->key;
		new->hash = old->hash;
		new->value = old->value;
	}
	free(oldEntries);
}

/* get or create entry */
static MapEntry *createEntry(
	Map *map,
	uint32_t hash,
	Boolean regrow
) {
	if (regrow && map->count >= map->loadFactor)
		growMap(map);

	size_t index = (size_t)hash & (map->capacity - 1);
	size_t start = index;
	do {
		if (map->entries[index].hash == hash)
			return map->entries+index;

		else if (!map->entries[index].hash) {

			map->entries[index].hash = hash;
			map->count++;
			return map->entries+index;
		}
		index = (index + 1) & (map->capacity - 1);

	} while (index != start);
	return NULL;
}

/* get entry */
static MapEntry *getEntry(Map *map, uint32_t hash) {

	if (!map->capacity)
		return NULL;

	size_t index = (size_t)hash & (map->capacity - 1);
	size_t start = index;
	do {
		if (map->entries[index].hash == hash)
			return map->entries+index;
		else if (!map->entries[index].hash)
			return NULL;

		index = (index + 1) & (map->capacity - 1);

	} while (index != start);
	return NULL;
}

/* custom destructor */
static void dtor(Map *map) {

	for (size_t i = 0; i < map->capacity; i++) {

		__std__decref(map->entries[i].key);
		__std__decrefAny(&map->entries[i].value);
	}
	if (map->entries)
		free(map->entries);
	map->entries = NULL;
}

/* initialize map */
extern Object *std__map__Map__init____0(Object *object) {

	MapClass.destructor = (ObjectDestructor)dtor;
	return NULL; /* std::none::None */
}

/* get value from map */
extern uint32_t std__hash__Hashable__hashOf____0(Object *object);

extern Any *std__map__Map____01b9d8a6__get__0(
	Any *__return, Object *object, Any *key__param
) {
	Map *map = (Map *)object->root;

	Object *key = *(Object **)&key__param->value;
	uint32_t hash = std__hash__Hashable__hashOf____0(key);

	MapEntry *entry = getEntry(map, hash);
	if (!entry) __std__panic("Out of bounds map access");

	*__return = entry->value;

	__std__delete(object);
	__std__delete(key);
	return __return;
}

/* set value in map */
extern Any *std__map__Map____01b9d8a6__set__0(
	Any *__return, Object *object, Any *key__param, Any *value
) {
	Map *map = (Map *)object->root;

	Object *key = *(Object **)&key__param->value;
	uint32_t hash = std__hash__Hashable__hashOf____0(key);

	MapEntry *entry = createEntry(map, hash, true);

	__std__increfAny(NULL, value);
	__std__decrefAny(&entry->value);
	__std__incref(key);
	__std__decref(entry->key);

	entry->value = *value;
	entry->key = key;

	*__return = *value;
	__std__delete(object);

	return __return;
}

/* check if we are at end of iterator */
extern Boolean std__map__MapIterator____802c4729__isAtEnd__0(
	Object *object
) {
	MapIterator *iterator = (MapIterator *)object->root;
	Map *map = iterator->map;

	Boolean value =
		!map->entries ||
		iterator->position >= map->capacity;

	__std__delete(object);
	return value;
}

/* get next item from iterator */
extern Object *std__pair__Pair____new0(
	Any *first__param, Any *second__param
);

extern Any *std__map__MapIterator____802c4729__next__0(
	Any *__return, Object *object
) {
	MapIterator *iterator = (MapIterator *)object->root;
	Map *map = iterator->map;

	while (iterator->position < map->capacity &&
	       !map->entries[iterator->position].key)
		iterator->position++;

	if (iterator->position >= map->capacity) {

		__return->type = 0;
		__return->value = 0;
		__std__delete(object);
		return __return;
	}
	MapEntry *entry = map->entries+iterator->position++;

	Any key__param = {
		.type = BaseTypeObject,
	};
	*(Object **)&key__param.value = entry->key;

	__return->type = BaseTypeObject;
	*(Object **)&__return->value = std__pair__Pair____new0(
		&key__param, &entry->value
	);
	while (iterator->position < map->capacity &&
	       !map->entries[iterator->position].key)
		iterator->position++;

	__std__delete(object);
	return __return;
}
