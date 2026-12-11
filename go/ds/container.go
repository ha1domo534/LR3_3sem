// Package ds содержит абстрактные структуры данных ЛР1–ЛР2, оформленные
// как типы с закрытыми полями и открытыми методами, и их текстовую
// сериализацию в формате JSON.
package ds

import (
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"os"
)

// Ошибки операций над структурами.
var (
	ErrEmpty     = errors.New("ds: структура пуста")
	ErrIndex     = errors.New("ds: индекс вне диапазона")
	ErrFormat    = errors.New("ds: неверный формат данных")
	ErrWrongType = errors.New("ds: тип в файле не совпадает")
)

// Container — общий интерфейс всех структур.
type Container interface {
	// Size возвращает число элементов.
	Size() int
	// Clear удаляет все элементы.
	Clear()
	// Items возвращает содержимое в порядке, достаточном для восстановления.
	Items() []string
	// TypeName — имя типа, записываемое в файл.
	TypeName() string
	// Restore заменяет содержимое элементами, полученными из Items.
	Restore(items []string) error
}

// document — текстовое представление структуры:
//
//	{"format": "ds-text-1", "type": "stack", "items": ["a", "b"]}
type document struct {
	Format string   `json:"format"`
	Type   string   `json:"type"`
	Items  []string `json:"items"`
}

const formatVersion = "ds-text-1"

// Save записывает структуру в текстовом формате JSON.
func Save(c Container, w io.Writer) error {
	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")
	items := c.Items()
	if items == nil {
		items = []string{}
	}
	return enc.Encode(document{Format: formatVersion, Type: c.TypeName(), Items: items})
}

// Load читает структуру из текстового формата. При ошибке содержимое
// контейнера не изменяется.
func Load(c Container, r io.Reader) error {
	var doc document
	dec := json.NewDecoder(r)
	dec.DisallowUnknownFields()
	if err := dec.Decode(&doc); err != nil {
		return fmt.Errorf("%w: %v", ErrFormat, err)
	}
	if doc.Format != formatVersion {
		return fmt.Errorf("%w: версия %q", ErrFormat, doc.Format)
	}
	if doc.Type != c.TypeName() {
		return fmt.Errorf("%w: ожидался %s, получен %s", ErrWrongType, c.TypeName(), doc.Type)
	}
	return c.Restore(doc.Items)
}

// SaveFile записывает структуру в файл.
func SaveFile(c Container, path string) (err error) {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer func() {
		if cerr := f.Close(); err == nil {
			err = cerr
		}
	}()
	return Save(c, f)
}

// LoadFile читает структуру из файла.
func LoadFile(c Container, path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer func() { _ = f.Close() }()
	return Load(c, f)
}
