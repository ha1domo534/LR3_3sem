package ds

// Stack — стек на основе односвязного списка (композиция), push и pop за O(1).
type Stack struct {
	items SinglyList
}

// NewStack создаёт пустой стек.
func NewStack() *Stack { return &Stack{} }

// Push кладёт элемент на вершину.
func (s *Stack) Push(v string) { s.items.PushFront(v) }

// Pop снимает элемент с вершины.
func (s *Stack) Pop() (string, error) { return s.items.PopFront() }

// Top возвращает вершину без удаления.
func (s *Stack) Top() (string, error) { return s.items.Front() }

// Size — число элементов.
func (s *Stack) Size() int { return s.items.Size() }

// Clear удаляет все элементы.
func (s *Stack) Clear() { s.items.Clear() }

// Items — элементы от вершины ко дну.
func (s *Stack) Items() []string { return s.items.Items() }

// TypeName — имя типа для сериализации.
func (s *Stack) TypeName() string { return "stack" }

// Restore заменяет содержимое; items идут от вершины ко дну.
func (s *Stack) Restore(items []string) error {
	s.Clear()
	for i := len(items) - 1; i >= 0; i-- {
		s.Push(items[i])
	}
	return nil
}

// Queue — очередь на основе двусвязного списка, push и pop за O(1).
type Queue struct {
	items DoublyList
}

// NewQueue создаёт пустую очередь.
func NewQueue() *Queue { return &Queue{} }

// Push добавляет элемент в хвост.
func (q *Queue) Push(v string) { q.items.PushBack(v) }

// Pop извлекает элемент из головы.
func (q *Queue) Pop() (string, error) { return q.items.PopFront() }

// Front возвращает первый элемент.
func (q *Queue) Front() (string, error) { return q.items.Front() }

// Back возвращает последний элемент.
func (q *Queue) Back() (string, error) { return q.items.Back() }

// Size — число элементов.
func (q *Queue) Size() int { return q.items.Size() }

// Clear удаляет все элементы.
func (q *Queue) Clear() { q.items.Clear() }

// Items — элементы от головы к хвосту.
func (q *Queue) Items() []string { return q.items.Items() }

// TypeName — имя типа для сериализации.
func (q *Queue) TypeName() string { return "queue" }

// Restore заменяет содержимое.
func (q *Queue) Restore(items []string) error {
	q.Clear()
	for _, v := range items {
		q.Push(v)
	}
	return nil
}
