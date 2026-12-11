package ds

import (
	"math/rand"
	"sort"
	"strconv"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestArray(t *testing.T) {
	a := NewArray()
	assert.Equal(t, 0, a.Size())
	for i := 0; i < 100; i++ {
		a.PushBack(strconv.Itoa(i))
	}
	assert.Equal(t, 100, a.Size())
	assert.GreaterOrEqual(t, a.Capacity(), 100)
	v, err := a.Get(99)
	require.NoError(t, err)
	assert.Equal(t, "99", v)

	require.NoError(t, a.Insert(0, "first"))
	require.NoError(t, a.Insert(a.Size(), "last"))
	assert.ErrorIs(t, a.Insert(1000, "x"), ErrIndex)
	assert.ErrorIs(t, a.Insert(-1, "x"), ErrIndex)
	assert.Equal(t, 0, a.Find("first"))
	assert.Equal(t, 101, a.Find("last"))
	assert.Equal(t, -1, a.Find("missing"))

	require.NoError(t, a.Set(1, "changed"))
	assert.ErrorIs(t, a.Set(500, "x"), ErrIndex)
	require.NoError(t, a.Erase(0))
	v, _ = a.Get(0)
	assert.Equal(t, "changed", v)
	assert.ErrorIs(t, a.Erase(500), ErrIndex)
	_, err = a.Get(-1)
	assert.ErrorIs(t, err, ErrIndex)

	a.Clear()
	assert.Equal(t, 0, a.Size())
	assert.Empty(t, a.Items())
	assert.Equal(t, "array", a.TypeName())
}

// Общие проверки для обоих списков.
type list interface {
	Container
	PushFront(string)
	PushBack(string)
	InsertAfter(string, string) bool
	InsertBefore(string, string) bool
	PopFront() (string, error)
	PopBack() (string, error)
	RemoveValue(string) bool
	Contains(string) bool
	Front() (string, error)
	Back() (string, error)
	At(int) (string, error)
}

func testList(t *testing.T, l list) {
	l.PushBack("b")
	l.PushFront("a")
	l.PushBack("c")
	assert.Equal(t, []string{"a", "b", "c"}, l.Items())

	assert.True(t, l.InsertAfter("a", "a2"))
	assert.True(t, l.InsertAfter("c", "d"))
	assert.True(t, l.InsertBefore("a", "start"))
	assert.True(t, l.InsertBefore("d", "c2"))
	assert.False(t, l.InsertAfter("zzz", "x"))
	assert.False(t, l.InsertBefore("zzz", "x"))
	assert.Equal(t, []string{"start", "a", "a2", "b", "c", "c2", "d"}, l.Items())

	front, _ := l.Front()
	back, _ := l.Back()
	assert.Equal(t, "start", front)
	assert.Equal(t, "d", back)
	for i, want := range l.Items() {
		got, err := l.At(i)
		require.NoError(t, err)
		assert.Equal(t, want, got)
	}
	_, err := l.At(100)
	assert.ErrorIs(t, err, ErrIndex)

	assert.True(t, l.Contains("c2"))
	assert.False(t, l.Contains("zzz"))
	assert.True(t, l.RemoveValue("d"))
	back, _ = l.Back()
	assert.Equal(t, "c2", back)
	assert.True(t, l.RemoveValue("start"))
	assert.False(t, l.RemoveValue("zzz"))

	v, _ := l.PopFront()
	assert.Equal(t, "a", v)
	v, _ = l.PopBack()
	assert.Equal(t, "c2", v)
	for l.Size() > 0 {
		_, err := l.PopBack()
		require.NoError(t, err)
	}
	_, err = l.PopFront()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = l.PopBack()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = l.Front()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = l.Back()
	assert.ErrorIs(t, err, ErrEmpty)

	l.PushBack("only")
	assert.True(t, l.RemoveValue("only"))
	l.PushBack("new") // голова и хвост сброшены корректно
	front, _ = l.Front()
	back, _ = l.Back()
	assert.Equal(t, "new", front)
	assert.Equal(t, "new", back)
	l.Clear()
	assert.Equal(t, 0, l.Size())
}

func TestSinglyList(t *testing.T) {
	l := NewSinglyList()
	testList(t, l)
	assert.Equal(t, "singly_list", l.TypeName())
}

func TestDoublyList(t *testing.T) {
	l := NewDoublyList()
	testList(t, l)
	assert.Equal(t, "doubly_list", l.TypeName())
	for _, v := range []string{"a", "b", "c"} {
		l.PushBack(v)
	}
	assert.Equal(t, []string{"c", "b", "a"}, l.ItemsReversed())
}

func TestStack(t *testing.T) {
	s := NewStack()
	_, err := s.Pop()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = s.Top()
	assert.ErrorIs(t, err, ErrEmpty)
	for _, v := range []string{"1", "2", "3"} {
		s.Push(v)
	}
	top, _ := s.Top()
	assert.Equal(t, "3", top)
	assert.Equal(t, []string{"3", "2", "1"}, s.Items())
	v, _ := s.Pop()
	assert.Equal(t, "3", v)
	assert.Equal(t, 2, s.Size())
	s.Clear()
	assert.Equal(t, 0, s.Size())
	assert.Equal(t, "stack", s.TypeName())
}

func TestQueue(t *testing.T) {
	q := NewQueue()
	_, err := q.Pop()
	assert.ErrorIs(t, err, ErrEmpty)
	for _, v := range []string{"a", "b", "c"} {
		q.Push(v)
	}
	front, _ := q.Front()
	back, _ := q.Back()
	assert.Equal(t, "a", front)
	assert.Equal(t, "c", back)
	v, _ := q.Pop()
	assert.Equal(t, "a", v)
	assert.Equal(t, []string{"b", "c"}, q.Items())
	q.Clear()
	assert.Equal(t, 0, q.Size())
	assert.Equal(t, "queue", q.TypeName())
}

func TestHashTableBasics(t *testing.T) {
	h := NewHashTable(0)
	assert.Equal(t, defaultBuckets, h.BucketCount())
	assert.True(t, h.Put("a", "1"))
	assert.False(t, h.Put("a", "2"))
	v, ok := h.Get("a")
	assert.True(t, ok)
	assert.Equal(t, "2", v)
	_, ok = h.Get("missing")
	assert.False(t, ok)
	assert.True(t, h.Contains("a"))
	assert.True(t, h.Remove("a"))
	assert.False(t, h.Remove("a"))
	assert.NotEqual(t, Hash("ab"), Hash("ba"))

	for i := 0; i < 1000; i++ {
		h.Put("k"+strconv.Itoa(i), strconv.Itoa(i))
	}
	assert.Equal(t, 1000, h.Size())
	assert.LessOrEqual(t, h.LoadFactor(), 0.75)
	keys := h.Keys()
	sort.Strings(keys)
	assert.Len(t, keys, 1000)
	h.Clear()
	assert.Equal(t, 0, h.Size())
	assert.Equal(t, "hash_table", h.TypeName())
}

func TestHashTableMatchesMap(t *testing.T) {
	h := NewHashTable(4)
	ref := map[string]string{}
	r := rand.New(rand.NewSource(42))
	for i := 0; i < 20000; i++ {
		key := strconv.Itoa(r.Intn(500))
		switch r.Intn(3) {
		case 0:
			v := strconv.Itoa(r.Int())
			h.Put(key, v)
			ref[key] = v
		case 1:
			_, had := ref[key]
			delete(ref, key)
			assert.Equal(t, had, h.Remove(key))
		default:
			want, has := ref[key]
			got, ok := h.Get(key)
			require.Equal(t, has, ok)
			assert.Equal(t, want, got)
		}
	}
	assert.Equal(t, len(ref), h.Size())
}

func TestCompleteBinaryTree(t *testing.T) {
	tree := NewCompleteBinaryTree()
	assert.True(t, tree.IsComplete())
	assert.Empty(t, tree.LevelOrder())
	for i := 1; i <= 7; i++ {
		tree.Insert(strconv.Itoa(i))
	}
	assert.Equal(t, []string{"1", "2", "3", "4", "5", "6", "7"}, tree.LevelOrder())
	assert.Equal(t, []string{"1", "2", "4", "5", "3", "6", "7"}, tree.Preorder())
	assert.Equal(t, []string{"4", "2", "5", "1", "6", "3", "7"}, tree.Inorder())
	assert.Equal(t, []string{"4", "5", "2", "6", "7", "3", "1"}, tree.Postorder())
	assert.Equal(t, 3, tree.Height())
	assert.True(t, tree.Contains("6"))
	assert.False(t, tree.Contains("60"))
	assert.Equal(t, "complete_binary_tree", tree.TypeName())

	for i := 8; i <= 200; i++ {
		tree.Insert(strconv.Itoa(i))
		require.True(t, tree.IsComplete())
	}
	assert.Equal(t, 8, tree.Height())

	assert.True(t, tree.Remove("3"))
	assert.False(t, tree.Contains("3"))
	assert.True(t, tree.Contains("200"))
	assert.False(t, tree.Remove("missing"))
	for tree.Size() > 0 {
		require.True(t, tree.Remove(tree.LevelOrder()[0]))
		require.True(t, tree.IsComplete())
	}
	assert.Equal(t, 0, tree.Height())
	tree.Insert("x")
	tree.Clear()
	assert.Equal(t, 0, tree.Size())
}

func TestIsCompleteDetectsGap(t *testing.T) {
	// Дерево с пропуском строится вручную: левого потомка у корня нет.
	tree := &CompleteBinaryTree{root: &tNode{value: "r", right: &tNode{value: "x"}}, size: 2}
	assert.False(t, tree.IsComplete())
}
