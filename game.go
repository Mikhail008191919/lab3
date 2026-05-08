package main

import "fmt"

func main() {
    var n, m int
    fmt.Print("Введите n и m: ")
    fmt.Scan(&n, &m)

    a := make([]int, n)
    fmt.Print("Введите ", n, " чисел: ")
    for i := 0; i < n; i++ {
        fmt.Scan(&a[i])
    }

    pref := make([]int, n+1)
    for i := 0; i < n; i++ {
        pref[i+1] = pref[i] + a[i]
    }

    scorePavel := 0
    scoreVika := 0
    pos := 0
    turn := 0
    lastPavel := -1
    lastVika := -1

    for pos < n {
        bestSum := -1000000
        bestK := 1
        limit := m
        if pos+limit > n {
            limit = n - pos
        }

        for k := 1; k <= limit; k++ {
            if turn == 0 && k == lastPavel {
                continue
            }
            if turn == 1 && k == lastVika {
                continue
            }

            cur := pref[pos+k] - pref[pos]
            if cur > bestSum {
                bestSum = cur
                bestK = k
            }
        }

        if turn == 0 {
            scorePavel += bestSum
            lastPavel = bestK
        } else {
            scoreVika += bestSum
            lastVika = bestK
        }

        pos += bestK
        turn = 1 - turn
    }

    if scorePavel > scoreVika {
        fmt.Println(1)
    } else {
        fmt.Println(0)
    }
}
