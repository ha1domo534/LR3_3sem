// Демонстрация: структуры через общий интерфейс Container и текстовая
// сериализация (JSON) в файл и обратно.
//
//	demo [каталог]   (по умолчанию — текущий)
package main

import (
	"fmt"
	"os"
	"path/filepath"
	"slices"
	"strconv"

	"lr3/ds"
)

func main() {
	dir := "."
	if len(os.Args) > 1 {
		dir = os.Args[1]
	}
	a, sl, dl, st, q, h, tr := ds.NewArray(), ds.NewSinglyList(), ds.NewDoublyList(), ds.NewStack(),
		ds.NewQueue(), ds.NewHashTable(0), ds.NewCompleteBinaryTree()
	for _, s := range []string{"alpha", "beta", "gamma", "delta"} {
		a.PushBack(s)
		sl.PushBack(s)
		dl.PushFront(s)
		st.Push(s)
		q.Push(s)
		h.Put(s, strconv.Itoa(len(s)))
		tr.Insert(s)
	}
	for _, c := range []ds.Container{a, sl, dl, st, q, h, tr} {
		path := filepath.Join(dir, c.TypeName()+".json")
		before := c.Items()
		if err := ds.SaveFile(c, path); err != nil {
			fmt.Fprintln(os.Stderr, "Ошибка записи:", err)
			os.Exit(1)
		}
		c.Clear()
		if err := ds.LoadFile(c, path); err != nil {
			fmt.Fprintln(os.Stderr, "Ошибка чтения:", err)
			os.Exit(1)
		}
		status := "OK"
		if !slices.Equal(before, c.Items()) {
			status = "MISMATCH"
		}
		fmt.Printf("%s: %v -> %s -> %v  %s\n", c.TypeName(), before, path, c.Items(), status)
	}
}
