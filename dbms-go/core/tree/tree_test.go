package tree

import (
	"strconv"
	"strings"
	"testing"

	"github.com/stretchr/testify/assert"

	"dbms-go/core/common"
)

func init() { common.Exit = func(int) { panic("exit") } }

func TestInsert(t *testing.T) {
	tr := &Tree{}
	insert(tr, "A")
	assert.Equal(t, "A", tr.root.value)
	insert(tr, "B")
	insert(tr, "C")
	assert.Equal(t, "A B C", toText(tr))
	assert.Panics(t, func() { insert(tr, "#") })
}

func TestInsertAt(t *testing.T) {
	tr := &Tree{}
	insertAt(tr, 0, "A")
	insertAt(tr, 2, "C")
	assert.Equal(t, "A # C", toText(tr))
	assert.Panics(t, func() { insertAt(tr, 0, "X") })
	assert.Panics(t, func() { insertAt(tr, 13, "X") })
	assert.Panics(t, func() { insertAt(tr, 1, "#") })
}

func TestContains(t *testing.T) {
	tr := &Tree{}
	assert.False(t, contains(tr, "A"))
	Load(tr, []string{"A", "B"})
	assert.True(t, contains(tr, "B"))
	assert.False(t, contains(tr, "Z"))
}

func TestIsComplete(t *testing.T) {
	tr := &Tree{}
	assert.True(t, isComplete(tr))
	Load(tr, []string{"A", "B", "C", "#", "E"})
	assert.False(t, isComplete(tr))
	insert(tr, "D")
	assert.True(t, isComplete(tr))
}

func TestIsFull(t *testing.T) {
	tr := &Tree{}
	insert(tr, "A")
	assert.True(t, isFull(tr))
	insert(tr, "B")
	assert.False(t, isFull(tr))
	insert(tr, "C")
	assert.True(t, isFull(tr))
}

func TestDrawUpright(t *testing.T) {
	tr := &Tree{}
	assert.Equal(t, "(пусто)", drawUpright(tr))
	Load(tr, []string{"1", "2", "3"})
	assert.True(t, strings.Contains(drawUpright(tr), "/"))
	assert.True(t, strings.Contains(drawUpright(tr), "\\"))
}

func TestPrint(t *testing.T) {
	tr := &Tree{}
	assert.Equal(t, "(пусто)", Print(tr))
	Load(tr, []string{"1", "2", "3"})
	assert.True(t, strings.HasPrefix(Print(tr), "1 [0]"))
	assert.True(t, strings.Contains(Print(tr), "По уровням: 1 2 3"))
}

func TestToText(t *testing.T) {
	tr := &Tree{}
	assert.Equal(t, "", ToText(tr))
	insert(tr, "A")
	assert.Equal(t, "A", ToText(tr))
	insertAt(tr, 2, "C")
	assert.Equal(t, "A # C", ToText(tr))
}

func TestLoad(t *testing.T) {
	tr := &Tree{}
	Load(tr, []string{"A", "B", "C", "#", "E"})
	assert.Equal(t, "A B C # E", ToText(tr))
	assert.True(t, contains(tr, "E"))
	assert.Panics(t, func() { Load(tr, []string{"X"}) })
}

func TestCommand(t *testing.T) {
	tr := &Tree{}
	Command(tr, "TINSERT", []string{"10"})
	Command(tr, "TINSERTAT", []string{"1", "20"})
	assert.Equal(t, "TRUE", Command(tr, "TGET", []string{"20"}))
	Command(tr, "TISCOMPLETE", nil)
	Command(tr, "TISFULL", nil)
	Command(tr, "TDRAW", nil)
	assert.Equal(t, "FALSE", Command(tr, "TGET", []string{"99"}))
	assert.Panics(t, func() { Command(tr, "TFOO", nil) })
}

func BenchmarkInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		tr := &Tree{}
		for j := 0; j < 100; j++ {
			insert(tr, strconv.Itoa(j))
		}
	}
}
