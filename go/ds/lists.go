package ds

// SinglyList — односвязный список с указателями на голову и хвост.
type SinglyList struct {
	head, tail *sNode
	size       int
}

type sNode struct {
	value string
	next  *sNode
}

// NewSinglyList создаёт пустой список.
func NewSinglyList() *SinglyList { return &SinglyList{} }

// PushFront добавляет элемент в начало, O(1).
func (l *SinglyList) PushFront(v string) {
	l.head = &sNode{value: v, next: l.head}
	if l.tail == nil {
		l.tail = l.head
	}
	l.size++
}

// PushBack добавляет элемент в конец, O(1).
func (l *SinglyList) PushBack(v string) {
	n := &sNode{value: v}
	if l.tail != nil {
		l.tail.next = n
	} else {
		l.head = n
	}
	l.tail = n
	l.size++
}

// InsertAfter вставляет v после первого вхождения target.
func (l *SinglyList) InsertAfter(target, v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == target {
			p.next = &sNode{value: v, next: p.next}
			if l.tail == p {
				l.tail = p.next
			}
			l.size++
			return true
		}
	}
	return false
}

// InsertBefore вставляет v перед первым вхождением target.
func (l *SinglyList) InsertBefore(target, v string) bool {
	if l.head != nil && l.head.value == target {
		l.PushFront(v)
		return true
	}
	for p := l.head; p != nil && p.next != nil; p = p.next {
		if p.next.value == target {
			p.next = &sNode{value: v, next: p.next}
			l.size++
			return true
		}
	}
	return false
}

// PopFront удаляет и возвращает первый элемент, O(1).
func (l *SinglyList) PopFront() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	v := l.head.value
	l.head = l.head.next
	if l.head == nil {
		l.tail = nil
	}
	l.size--
	return v, nil
}

// PopBack удаляет и возвращает последний элемент, O(n).
func (l *SinglyList) PopBack() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	if l.head == l.tail {
		return l.PopFront()
	}
	p := l.head
	for p.next != l.tail {
		p = p.next
	}
	v := l.tail.value
	p.next, l.tail = nil, p
	l.size--
	return v, nil
}

// RemoveValue удаляет первое вхождение v.
func (l *SinglyList) RemoveValue(v string) bool {
	var prev *sNode
	for p := l.head; p != nil; prev, p = p, p.next {
		if p.value != v {
			continue
		}
		if prev == nil {
			l.head = p.next
		} else {
			prev.next = p.next
		}
		if l.tail == p {
			l.tail = prev
		}
		l.size--
		return true
	}
	return false
}

// Contains проверяет наличие элемента, O(n).
func (l *SinglyList) Contains(v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == v {
			return true
		}
	}
	return false
}

// Front возвращает первый элемент.
func (l *SinglyList) Front() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	return l.head.value, nil
}

// Back возвращает последний элемент.
func (l *SinglyList) Back() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	return l.tail.value, nil
}

// At возвращает элемент по индексу, O(n).
func (l *SinglyList) At(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", ErrIndex
	}
	p := l.head
	for ; index > 0; index-- {
		p = p.next
	}
	return p.value, nil
}

// Size — число элементов.
func (l *SinglyList) Size() int { return l.size }

// Clear удаляет все элементы.
func (l *SinglyList) Clear() { l.head, l.tail, l.size = nil, nil, 0 }

// Items — элементы от головы к хвосту.
func (l *SinglyList) Items() []string {
	out := make([]string, 0, l.size)
	for p := l.head; p != nil; p = p.next {
		out = append(out, p.value)
	}
	return out
}

// TypeName — имя типа для сериализации.
func (l *SinglyList) TypeName() string { return "singly_list" }

// Restore заменяет содержимое.
func (l *SinglyList) Restore(items []string) error {
	l.Clear()
	for _, v := range items {
		l.PushBack(v)
	}
	return nil
}

// DoublyList — двусвязный список: операции в обоих концах O(1).
type DoublyList struct {
	head, tail *dNode
	size       int
}

type dNode struct {
	value      string
	prev, next *dNode
}

// NewDoublyList создаёт пустой список.
func NewDoublyList() *DoublyList { return &DoublyList{} }

// PushFront добавляет элемент в начало.
func (l *DoublyList) PushFront(v string) {
	n := &dNode{value: v, next: l.head}
	if l.head != nil {
		l.head.prev = n
	} else {
		l.tail = n
	}
	l.head = n
	l.size++
}

// PushBack добавляет элемент в конец.
func (l *DoublyList) PushBack(v string) {
	n := &dNode{value: v, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	} else {
		l.head = n
	}
	l.tail = n
	l.size++
}

func (l *DoublyList) find(v string) *dNode {
	for p := l.head; p != nil; p = p.next {
		if p.value == v {
			return p
		}
	}
	return nil
}

// InsertAfter вставляет v после первого вхождения target.
func (l *DoublyList) InsertAfter(target, v string) bool {
	p := l.find(target)
	if p == nil {
		return false
	}
	if p == l.tail {
		l.PushBack(v)
		return true
	}
	n := &dNode{value: v, prev: p, next: p.next}
	p.next.prev = n
	p.next = n
	l.size++
	return true
}

// InsertBefore вставляет v перед первым вхождением target.
func (l *DoublyList) InsertBefore(target, v string) bool {
	p := l.find(target)
	if p == nil {
		return false
	}
	if p == l.head {
		l.PushFront(v)
		return true
	}
	n := &dNode{value: v, prev: p.prev, next: p}
	p.prev.next = n
	p.prev = n
	l.size++
	return true
}

func (l *DoublyList) unlink(n *dNode) {
	if n.prev != nil {
		n.prev.next = n.next
	} else {
		l.head = n.next
	}
	if n.next != nil {
		n.next.prev = n.prev
	} else {
		l.tail = n.prev
	}
	l.size--
}

// PopFront удаляет и возвращает первый элемент.
func (l *DoublyList) PopFront() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	v := l.head.value
	l.unlink(l.head)
	return v, nil
}

// PopBack удаляет и возвращает последний элемент.
func (l *DoublyList) PopBack() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	v := l.tail.value
	l.unlink(l.tail)
	return v, nil
}

// RemoveValue удаляет первое вхождение v.
func (l *DoublyList) RemoveValue(v string) bool {
	p := l.find(v)
	if p == nil {
		return false
	}
	l.unlink(p)
	return true
}

// Contains проверяет наличие элемента.
func (l *DoublyList) Contains(v string) bool { return l.find(v) != nil }

// Front возвращает первый элемент.
func (l *DoublyList) Front() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	return l.head.value, nil
}

// Back возвращает последний элемент.
func (l *DoublyList) Back() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	return l.tail.value, nil
}

// At возвращает элемент по индексу, проходя от ближайшего конца.
func (l *DoublyList) At(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", ErrIndex
	}
	if index < l.size/2 {
		p := l.head
		for ; index > 0; index-- {
			p = p.next
		}
		return p.value, nil
	}
	p := l.tail
	for i := l.size - 1; i > index; i-- {
		p = p.prev
	}
	return p.value, nil
}

// ItemsReversed — элементы от хвоста к голове.
func (l *DoublyList) ItemsReversed() []string {
	out := make([]string, 0, l.size)
	for p := l.tail; p != nil; p = p.prev {
		out = append(out, p.value)
	}
	return out
}

// Size — число элементов.
func (l *DoublyList) Size() int { return l.size }

// Clear удаляет все элементы.
func (l *DoublyList) Clear() { l.head, l.tail, l.size = nil, nil, 0 }

// Items — элементы от головы к хвосту.
func (l *DoublyList) Items() []string {
	out := make([]string, 0, l.size)
	for p := l.head; p != nil; p = p.next {
		out = append(out, p.value)
	}
	return out
}

// TypeName — имя типа для сериализации.
func (l *DoublyList) TypeName() string { return "doubly_list" }

// Restore заменяет содержимое.
func (l *DoublyList) Restore(items []string) error {
	l.Clear()
	for _, v := range items {
		l.PushBack(v)
	}
	return nil
}
