package ds

import "fmt"

// HashTable — хеш-таблица «строка -> строка», метод цепочек (из ЛР2).
// Хеш-функция FNV-1a, таблица удваивается при загрузке выше 0,75.
type HashTable struct {
	buckets []*hNode
	size    int
}

type hNode struct {
	key, value string
	next       *hNode
}

const defaultBuckets = 16

// NewHashTable создаёт таблицу с заданным числом корзин.
func NewHashTable(buckets int) *HashTable {
	if buckets <= 0 {
		buckets = defaultBuckets
	}
	return &HashTable{buckets: make([]*hNode, buckets)}
}

// Hash — 64-битная FNV-1a.
func Hash(key string) uint64 {
	h := uint64(14695981039346656037)
	for i := 0; i < len(key); i++ {
		h ^= uint64(key[i])
		h *= 1099511628211
	}
	return h
}

func (t *HashTable) index(key string) int { return int(Hash(key) % uint64(len(t.buckets))) }

func (t *HashTable) find(key string) *hNode {
	for p := t.buckets[t.index(key)]; p != nil; p = p.next {
		if p.key == key {
			return p
		}
	}
	return nil
}

// Put вставляет или заменяет значение; true — если ключ новый.
func (t *HashTable) Put(key, value string) bool {
	if n := t.find(key); n != nil {
		n.value = value
		return false
	}
	if (t.size+1)*4 > len(t.buckets)*3 {
		t.rehash(len(t.buckets) * 2)
	}
	i := t.index(key)
	t.buckets[i] = &hNode{key: key, value: value, next: t.buckets[i]}
	t.size++
	return true
}

// Get возвращает значение и признак наличия ключа.
func (t *HashTable) Get(key string) (string, bool) {
	if n := t.find(key); n != nil {
		return n.value, true
	}
	return "", false
}

// Contains проверяет наличие ключа.
func (t *HashTable) Contains(key string) bool { return t.find(key) != nil }

// Remove удаляет ключ.
func (t *HashTable) Remove(key string) bool {
	i := t.index(key)
	var prev *hNode
	for p := t.buckets[i]; p != nil; prev, p = p, p.next {
		if p.key != key {
			continue
		}
		if prev == nil {
			t.buckets[i] = p.next
		} else {
			prev.next = p.next
		}
		t.size--
		return true
	}
	return false
}

func (t *HashTable) rehash(buckets int) {
	old := t.buckets
	t.buckets = make([]*hNode, buckets)
	for _, head := range old {
		for p := head; p != nil; {
			next := p.next
			i := t.index(p.key)
			p.next = t.buckets[i]
			t.buckets[i] = p
			p = next
		}
	}
}

// Keys возвращает все ключи.
func (t *HashTable) Keys() []string {
	out := make([]string, 0, t.size)
	for _, head := range t.buckets {
		for p := head; p != nil; p = p.next {
			out = append(out, p.key)
		}
	}
	return out
}

// BucketCount — число корзин.
func (t *HashTable) BucketCount() int { return len(t.buckets) }

// LoadFactor — коэффициент заполнения.
func (t *HashTable) LoadFactor() float64 { return float64(t.size) / float64(len(t.buckets)) }

// Size — число ключей.
func (t *HashTable) Size() int { return t.size }

// Clear удаляет все ключи.
func (t *HashTable) Clear() { t.buckets, t.size = make([]*hNode, defaultBuckets), 0 }

// Items — пары ключ, значение подряд.
func (t *HashTable) Items() []string {
	out := make([]string, 0, 2*t.size)
	for _, head := range t.buckets {
		for p := head; p != nil; p = p.next {
			out = append(out, p.key, p.value)
		}
	}
	return out
}

// TypeName — имя типа для сериализации.
func (t *HashTable) TypeName() string { return "hash_table" }

// Restore заменяет содержимое; число элементов должно быть чётным.
func (t *HashTable) Restore(items []string) error {
	if len(items)%2 != 0 {
		return fmt.Errorf("%w: нечётное число элементов", ErrFormat)
	}
	t.Clear()
	for i := 0; i < len(items); i += 2 {
		t.Put(items[i], items[i+1])
	}
	return nil
}
