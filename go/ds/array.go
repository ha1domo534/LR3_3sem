package ds

// Array — динамический массив строк с удвоением ёмкости.
type Array struct {
	data []string
	size int
}

const initialCapacity = 4

// NewArray создаёт пустой массив.
func NewArray() *Array { return &Array{data: make([]string, initialCapacity)} }

func (a *Array) grow() {
	bigger := make([]string, max(len(a.data)*2, initialCapacity))
	copy(bigger, a.data[:a.size])
	a.data = bigger
}

// PushBack добавляет элемент в конец, амортизированно O(1).
func (a *Array) PushBack(v string) {
	if a.size == len(a.data) {
		a.grow()
	}
	a.data[a.size] = v
	a.size++
}

// Insert вставляет элемент в позицию index (0..Size), O(n).
func (a *Array) Insert(index int, v string) error {
	if index < 0 || index > a.size {
		return ErrIndex
	}
	if a.size == len(a.data) {
		a.grow()
	}
	copy(a.data[index+1:a.size+1], a.data[index:a.size])
	a.data[index] = v
	a.size++
	return nil
}

// Erase удаляет элемент с индексом index, O(n).
func (a *Array) Erase(index int) error {
	if index < 0 || index >= a.size {
		return ErrIndex
	}
	copy(a.data[index:], a.data[index+1:a.size])
	a.size--
	a.data[a.size] = ""
	return nil
}

// Get возвращает элемент по индексу, O(1).
func (a *Array) Get(index int) (string, error) {
	if index < 0 || index >= a.size {
		return "", ErrIndex
	}
	return a.data[index], nil
}

// Set заменяет элемент по индексу.
func (a *Array) Set(index int, v string) error {
	if index < 0 || index >= a.size {
		return ErrIndex
	}
	a.data[index] = v
	return nil
}

// Find возвращает индекс первого вхождения или -1.
func (a *Array) Find(v string) int {
	for i := 0; i < a.size; i++ {
		if a.data[i] == v {
			return i
		}
	}
	return -1
}

// Capacity — текущая ёмкость.
func (a *Array) Capacity() int { return len(a.data) }

// Size — число элементов.
func (a *Array) Size() int { return a.size }

// Clear удаляет все элементы.
func (a *Array) Clear() { a.data, a.size = make([]string, initialCapacity), 0 }

// Items возвращает копию элементов.
func (a *Array) Items() []string { return append([]string{}, a.data[:a.size]...) }

// TypeName — имя типа для сериализации.
func (a *Array) TypeName() string { return "array" }

// Restore заменяет содержимое.
func (a *Array) Restore(items []string) error {
	a.Clear()
	for _, v := range items {
		a.PushBack(v)
	}
	return nil
}
