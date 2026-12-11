package ds

import (
	"bytes"
	"errors"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

var samples = []string{"", "plain", "with space", "line\nbreak", "quote\"inside", "кириллица", "tab\tchar"}

func filled() []Container {
	a, sl, dl, st, q, h, tr := NewArray(), NewSinglyList(), NewDoublyList(), NewStack(), NewQueue(),
		NewHashTable(4), NewCompleteBinaryTree()
	for _, s := range samples {
		a.PushBack(s)
		sl.PushBack(s)
		dl.PushFront(s)
		st.Push(s)
		q.Push(s)
		h.Put(s, "v:"+s)
		tr.Insert(s)
	}
	return []Container{a, sl, dl, st, q, h, tr}
}

func empties() []Container {
	return []Container{NewArray(), NewSinglyList(), NewDoublyList(), NewStack(), NewQueue(), NewHashTable(0),
		NewCompleteBinaryTree()}
}

func TestRoundTripAllTypes(t *testing.T) {
	src, dst := filled(), empties()
	for i := range src {
		var buf bytes.Buffer
		require.NoError(t, Save(src[i], &buf))
		assert.Contains(t, buf.String(), `"type": "`+src[i].TypeName()+`"`)
		require.NoError(t, Load(dst[i], &buf), src[i].TypeName())
		if src[i].TypeName() == "hash_table" {
			assert.ElementsMatch(t, src[i].Items(), dst[i].Items())
		} else {
			assert.Equal(t, src[i].Items(), dst[i].Items(), src[i].TypeName())
		}
	}
}

func TestSaveEmptyWritesEmptyList(t *testing.T) {
	var buf bytes.Buffer
	require.NoError(t, Save(NewSinglyList(), &buf))
	assert.Contains(t, buf.String(), `"items": []`)
	l := NewSinglyList()
	l.PushBack("old")
	require.NoError(t, Load(l, &buf))
	assert.Equal(t, 0, l.Size())
}

func TestLoadRejectsBadInput(t *testing.T) {
	a := NewArray()
	a.PushBack("keep")
	cases := map[string]string{
		"не JSON":       "not json",
		"обрезанный":    `{"format": "ds-text-1", "type": "array", "items": ["a"`,
		"другая версия": `{"format": "ds-text-9", "type": "array", "items": []}`,
		"лишнее поле":   `{"format": "ds-text-1", "type": "array", "items": [], "evil": 1}`,
		"не строки":     `{"format": "ds-text-1", "type": "array", "items": [1, 2]}`,
	}
	for name, input := range cases {
		err := Load(a, strings.NewReader(input))
		assert.ErrorIs(t, err, ErrFormat, name)
	}
	err := Load(a, strings.NewReader(`{"format": "ds-text-1", "type": "stack", "items": []}`))
	assert.ErrorIs(t, err, ErrWrongType)
	assert.Equal(t, []string{"keep"}, a.Items(), "при ошибке содержимое не меняется")

	h := NewHashTable(0)
	err = Load(h, strings.NewReader(`{"format": "ds-text-1", "type": "hash_table", "items": ["k"]}`))
	assert.ErrorIs(t, err, ErrFormat)
}

func TestFileRoundTrip(t *testing.T) {
	path := filepath.Join(t.TempDir(), "queue.json")
	q := NewQueue()
	q.Push("first")
	q.Push("second")
	require.NoError(t, SaveFile(q, path))
	data, err := os.ReadFile(path)
	require.NoError(t, err)
	assert.Contains(t, string(data), "second")

	q2 := NewQueue()
	require.NoError(t, LoadFile(q2, path))
	assert.Equal(t, q.Items(), q2.Items())

	missing := filepath.Join(t.TempDir(), "missing.json")
	assert.True(t, errors.Is(LoadFile(q2, missing), os.ErrNotExist))
	assert.Error(t, SaveFile(q, filepath.Join(t.TempDir(), "no", "such", "dir.json")))
}

// failingWriter имитирует ошибку записи.
type failingWriter struct{}

func (failingWriter) Write([]byte) (int, error) { return 0, errors.New("disk full") }

func TestSaveReportsWriteError(t *testing.T) {
	assert.Error(t, Save(NewArray(), failingWriter{}))
}
