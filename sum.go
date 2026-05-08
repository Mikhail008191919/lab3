package main

import "fmt"

func gcd(a, b int) int {
    for b != 0 {
        a, b = b, a%b
    }
    return a
}

func main() {
    var a, b int
    fmt.Print("Введите a и b (1..10): ")
    fmt.Scan(&a, &b)

    if b == 1 {
        fmt.Println("infinity")
        return
    }

    sum := 0.0
    for n := 1; n <= 100; n++ {
        num := 1.0
        den := 1.0
        for i := 0; i < a; i++ {
            num *= float64(n)
        }
        for i := 0; i < n; i++ {
            den *= float64(b)
        }
        term := num / den
        sum += term
        if term < 0.000001 {
            break
        }
    }

    numerator := int(sum*10000 + 0.5)
    denominator := 10000
    g := gcd(numerator, denominator)
    numerator /= g
    denominator /= g

    fmt.Printf("%d/%d\n", numerator, denominator)
}
