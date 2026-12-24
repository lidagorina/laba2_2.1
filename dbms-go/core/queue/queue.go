package queue

import (
	"dbms-go/core/common"
)

type QNode struct {
	value string
	next  *QNode
}

type Queue struct {
	head *QNode
	tail *QNode
}

func push(q *Queue, value string) {
	node := &QNode{value: value}
	if q.tail == nil {
		q.head = node
	} else {
		q.tail.next = node
	}
	q.tail = node
}

func pop(q *Queue) string {
	if q.head == nil {
		common.Fail("очередь пуста")
	}
	value := q.head.value
	q.head = q.head.next
	if q.head == nil {
		q.tail = nil
	}
	return value
}

func toString(q *Queue) string {
	if q.head == nil {
		return "(пусто)"
	}
	result := "начало -> "
	for cur := q.head; cur != nil; cur = cur.next {
		if cur != q.head {
			result += " | "
		}
		result += cur.value
	}
	return result + " <- конец"
}

func toText(q *Queue) string {
	result := ""
	for cur := q.head; cur != nil; cur = cur.next {
		if cur != q.head {
			result += " "
		}
		result += cur.value
	}
	return result
}
