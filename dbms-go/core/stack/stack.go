package stack

import (
	"dbms-go/core/common"
)

type SNode struct {
	value string
	next  *SNode // элемент, который лежит ниже
}

type Stack struct {
	top *SNode
}

func push(s *Stack, value string) {
	s.top = &SNode{value: value, next: s.top}
}

func pop(s *Stack) string {
	if s.top == nil {
		common.Fail("стек пуст")
	}
	value := s.top.value
	s.top = s.top.next
	return value
}

func toString(s *Stack) string {
	if s.top == nil {
		return "(пусто)"
	}
	result := "вершина -> "
	for cur := s.top; cur != nil; cur = cur.next {
		if cur != s.top {
			result += " | "
		}
		result += cur.value
	}
	return result
}

func toText(s *Stack) string {
	result := ""
	for cur := s.top; cur != nil; cur = cur.next {
		if cur != s.top {
			result += " "
		}
		result += cur.value
	}
	return result
}
