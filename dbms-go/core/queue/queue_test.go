package queue

import (
	"testing"

	"github.com/stretchr/testify/assert"

	"dbms-go/core/common"
)

func init() { common.Exit = func(int) { panic("exit") } }

func TestPush(t *testing.T) {
	q := &Queue{}
	push(q, "a")
	assert.True(t, q.head == q.tail)
	push(q, "b")
	assert.Equal(t, "b", q.tail.value)
	assert.Equal(t, "a b", toText(q))
}

func TestPop(t *testing.T) {
	q := &Queue{}
	push(q, "a")
	push(q, "b")
	assert.Equal(t, "a", pop(q))
	assert.Equal(t, "b", pop(q))
	assert.Panics(t, func() { pop(q) })
}

func TestPrint(t *testing.T) {
	q := &Queue{}
	assert.Equal(t, "(пусто)", Print(q))
	push(q, "a")
	assert.Equal(t, "начало -> a <- конец", Print(q))
	push(q, "b")
	assert.Equal(t, "начало -> a | b <- конец", Print(q))
}

func TestToText(t *testing.T) {
	q := &Queue{}
	assert.Equal(t, "", ToText(q))
	push(q, "a")
	assert.Equal(t, "a", ToText(q))
	push(q, "b")
	assert.Equal(t, "a b", ToText(q))
}

func TestLoad(t *testing.T) {
	q := &Queue{}
	Load(q, []string{})
	assert.True(t, q.head == nil)
	Load(q, []string{"a", "b"})
	assert.Equal(t, "a", pop(q))
	assert.Equal(t, "b", pop(q))
}

func TestCommand(t *testing.T) {
	q := &Queue{}
	assert.Equal(t, "a", Command(q, "QPUSH", []string{"a"}))
	assert.Equal(t, "a", Command(q, "QPOP", nil))
	assert.Panics(t, func() { Command(q, "QFOO", nil) })
}

func BenchmarkPushPop(b *testing.B) {
	q := &Queue{}
	for i := 0; i < b.N; i++ {
		push(q, "x")
		pop(q)
	}
}
