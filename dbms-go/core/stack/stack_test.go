package stack

import (
	"testing"

	"github.com/stretchr/testify/assert"

	"dbms-go/core/common"
)

func init() { common.Exit = func(int) { panic("exit") } }

func TestPush(t *testing.T) {
	s := &Stack{}
	push(s, "a")
	assert.Equal(t, "a", s.top.value)
	push(s, "b")
	assert.Equal(t, "b", s.top.value)
	assert.Equal(t, "b a", toText(s))
}

func TestPop(t *testing.T) {
	s := &Stack{}
	push(s, "a")
	push(s, "b")
	assert.Equal(t, "b", pop(s))
	assert.Equal(t, "a", pop(s))
	assert.Panics(t, func() { pop(s) })
}

func TestPrint(t *testing.T) {
	s := &Stack{}
	assert.Equal(t, "(пусто)", Print(s))
	push(s, "a")
	assert.Equal(t, "вершина -> a", Print(s))
	push(s, "b")
	assert.Equal(t, "вершина -> b | a", Print(s))
}

func TestToText(t *testing.T) {
	s := &Stack{}
	assert.Equal(t, "", ToText(s))
	push(s, "a")
	assert.Equal(t, "a", ToText(s))
	push(s, "b")
	assert.Equal(t, "b a", ToText(s))
}

func TestLoad(t *testing.T) {
	s := &Stack{}
	Load(s, []string{})
	assert.True(t, s.top == nil)
	Load(s, []string{"b", "a"})
	assert.Equal(t, "b", pop(s))
	assert.Equal(t, "a", pop(s))
}

func TestCommand(t *testing.T) {
	s := &Stack{}
	assert.Equal(t, "a", Command(s, "SPUSH", []string{"a"}))
	assert.Equal(t, "a", Command(s, "SPOP", nil))
	assert.Panics(t, func() { Command(s, "SFOO", nil) })
}

func BenchmarkPushPop(b *testing.B) {
	s := &Stack{}
	for i := 0; i < b.N; i++ {
		push(s, "x")
		pop(s)
	}
}
