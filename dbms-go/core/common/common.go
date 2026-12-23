// Пакет common — общее

package common

import (
	"fmt"
	"os"
	"strconv"
)

// Exit — выход из программы (в тестах подменяется)
var Exit = os.Exit

// Fail — напечатать ошибку и сразу завершить программу.
func Fail(message string) {
	fmt.Println("Ошибка:", message)
	Exit(1)
}

// проверить, что у команды нужное число аргументов
func NeedArgs(args []string, count int, format string) {
	if len(args) != count {
		Fail("неверное число аргументов, формат: " + format)
	}
}

// перевести строку в номер/индекс
func ToIndex(text string) int {
	if text == "" || len(text) > 9 {
		Fail("'" + text + "' — не индекс")
	}
	for _, c := range text {
		if c < '0' || c > '9' {
			Fail("'" + text + "' — не индекс")
		}
	}
	number, _ := strconv.Atoi(text)
	return number
}
