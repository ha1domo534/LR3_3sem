package ds

import (
	"bytes"
	"strconv"
	"testing"
)

func keys(n int) []string {
	out := make([]string, n)
	for i := range out {
		out[i] = "key" + strconv.Itoa(i*7919)
	}
	return out
}

func BenchmarkArrayPushBack(b *testing.B) {
	for _, n := range []int{100, 10000} {
		ks := keys(n)
		b.Run(strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				a := NewArray()
				for _, k := range ks {
					a.PushBack(k)
				}
			}
		})
	}
}

func BenchmarkArrayInsertFront(b *testing.B) {
	for _, n := range []int{256, 4096} {
		b.Run(strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				a := NewArray()
				for j := 0; j < n; j++ {
					_ = a.Insert(0, "x")
				}
			}
		})
	}
}

func BenchmarkSinglyListPushBack(b *testing.B) {
	ks := keys(10000)
	for i := 0; i < b.N; i++ {
		l := NewSinglyList()
		for _, k := range ks {
			l.PushBack(k)
		}
	}
}

func BenchmarkStackPushPop(b *testing.B) {
	s := NewStack()
	for i := 0; i < b.N; i++ {
		s.Push("v")
		_, _ = s.Pop()
	}
}

func BenchmarkQueuePushPop(b *testing.B) {
	q := NewQueue()
	for i := 0; i < b.N; i++ {
		q.Push("v")
		_, _ = q.Pop()
	}
}

func BenchmarkHashTablePut(b *testing.B) {
	ks := keys(10000)
	for i := 0; i < b.N; i++ {
		h := NewHashTable(0)
		for _, k := range ks {
			h.Put(k, k)
		}
	}
}

func BenchmarkHashTableGet(b *testing.B) {
	for _, n := range []int{1000, 100000} {
		ks := keys(n)
		h := NewHashTable(0)
		for _, k := range ks {
			h.Put(k, k)
		}
		b.Run(strconv.Itoa(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				_, _ = h.Get(ks[i%n])
			}
		})
	}
}

func BenchmarkTreeInsert(b *testing.B) {
	ks := keys(10000)
	for i := 0; i < b.N; i++ {
		t := NewCompleteBinaryTree()
		for _, k := range ks {
			t.Insert(k)
		}
	}
}

func BenchmarkSerializeArray(b *testing.B) {
	a := NewArray()
	for _, k := range keys(10000) {
		a.PushBack(k)
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		var buf bytes.Buffer
		_ = Save(a, &buf)
		_ = Load(NewArray(), &buf)
	}
}
