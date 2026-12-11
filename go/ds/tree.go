package ds

import "strconv"

// CompleteBinaryTree — полное бинарное дерево (вариант дерева ЛР1).
// Позиция узла с номером n (нумерация по уровням с 1) задаётся двоичной
// записью n, поэтому вставка выполняется за O(log n).
type CompleteBinaryTree struct {
	root *tNode
	size int
}

type tNode struct {
	value       string
	left, right *tNode
}

// NewCompleteBinaryTree создаёт пустое дерево.
func NewCompleteBinaryTree() *CompleteBinaryTree { return &CompleteBinaryTree{} }

func (t *CompleteBinaryTree) nodeAt(position int) *tNode {
	if position < 1 || position > t.size {
		return nil
	}
	bit := 1
	for bit <= position {
		bit <<= 1
	}
	cur := t.root
	for bit >>= 2; bit > 0 && cur != nil; bit >>= 1 {
		if position&bit != 0 {
			cur = cur.right
		} else {
			cur = cur.left
		}
	}
	return cur
}

// Insert добавляет значение в первую свободную позицию последнего уровня.
func (t *CompleteBinaryTree) Insert(v string) {
	n := &tNode{value: v}
	t.size++
	if t.size == 1 {
		t.root = n
		return
	}
	parent := t.nodeAt(t.size / 2)
	if t.size%2 == 0 {
		parent.left = n
	} else {
		parent.right = n
	}
}

func (t *CompleteBinaryTree) find(v string) *tNode {
	if t.root == nil {
		return nil
	}
	queue := []*tNode{t.root}
	for len(queue) > 0 {
		n := queue[0]
		queue = queue[1:]
		if n.value == v {
			return n
		}
		if n.left != nil {
			queue = append(queue, n.left)
		}
		if n.right != nil {
			queue = append(queue, n.right)
		}
	}
	return nil
}

// Remove удаляет значение: на его место ставится значение последнего узла,
// последний узел удаляется, дерево остаётся полным.
func (t *CompleteBinaryTree) Remove(v string) bool {
	target := t.find(v)
	if target == nil {
		return false
	}
	if t.size == 1 {
		t.root, t.size = nil, 0
		return true
	}
	last := t.nodeAt(t.size)
	parent := t.nodeAt(t.size / 2)
	target.value = last.value
	if parent.right == last {
		parent.right = nil
	} else {
		parent.left = nil
	}
	t.size--
	return true
}

// Contains проверяет наличие значения.
func (t *CompleteBinaryTree) Contains(v string) bool { return t.find(v) != nil }

// Height — число уровней, O(log n).
func (t *CompleteBinaryTree) Height() int {
	h := 0
	for n := t.size; n > 0; n >>= 1 {
		h++
	}
	return h
}

// IsComplete проверяет свойство полноты обходом в ширину.
func (t *CompleteBinaryTree) IsComplete() bool {
	if t.root == nil {
		return true
	}
	queue := []*tNode{t.root}
	gap := false
	for len(queue) > 0 {
		n := queue[0]
		queue = queue[1:]
		for _, child := range []*tNode{n.left, n.right} {
			if child == nil {
				gap = true
				continue
			}
			if gap {
				return false
			}
			queue = append(queue, child)
		}
	}
	return true
}

// LevelOrder — обход в ширину на очереди из этого же пакета (хранит номера узлов).
func (t *CompleteBinaryTree) LevelOrder() []string {
	out := make([]string, 0, t.size)
	if t.root == nil {
		return out
	}
	q := NewQueue()
	q.Push("1")
	for q.Size() > 0 {
		s, _ := q.Pop()
		pos, _ := strconv.Atoi(s)
		out = append(out, t.nodeAt(pos).value)
		if 2*pos <= t.size {
			q.Push(strconv.Itoa(2 * pos))
		}
		if 2*pos+1 <= t.size {
			q.Push(strconv.Itoa(2*pos + 1))
		}
	}
	return out
}

// Preorder — прямой обход (корень, левое, правое).
func (t *CompleteBinaryTree) Preorder() []string {
	var out []string
	var walk func(*tNode)
	walk = func(n *tNode) {
		if n == nil {
			return
		}
		out = append(out, n.value)
		walk(n.left)
		walk(n.right)
	}
	walk(t.root)
	return out
}

// Inorder — симметричный обход (левое, корень, правое).
func (t *CompleteBinaryTree) Inorder() []string {
	var out []string
	var walk func(*tNode)
	walk = func(n *tNode) {
		if n == nil {
			return
		}
		walk(n.left)
		out = append(out, n.value)
		walk(n.right)
	}
	walk(t.root)
	return out
}

// Postorder — обратный обход (левое, правое, корень).
func (t *CompleteBinaryTree) Postorder() []string {
	var out []string
	var walk func(*tNode)
	walk = func(n *tNode) {
		if n == nil {
			return
		}
		walk(n.left)
		walk(n.right)
		out = append(out, n.value)
	}
	walk(t.root)
	return out
}

// Size — число узлов.
func (t *CompleteBinaryTree) Size() int { return t.size }

// Clear удаляет все узлы.
func (t *CompleteBinaryTree) Clear() { t.root, t.size = nil, 0 }

// Items — значения по уровням.
func (t *CompleteBinaryTree) Items() []string { return t.LevelOrder() }

// TypeName — имя типа для сериализации.
func (t *CompleteBinaryTree) TypeName() string { return "complete_binary_tree" }

// Restore заменяет содержимое значениями по уровням.
func (t *CompleteBinaryTree) Restore(items []string) error {
	t.Clear()
	for _, v := range items {
		t.Insert(v)
	}
	return nil
}
