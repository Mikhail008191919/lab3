package main

import (
    "fmt"
    "math"
)

func calculateY(x float64) float64 {
    if x <= 0 {
        return math.NaN()
    }
    return math.Log2(x) / 2.0
}

func main() {
    var xStart, xEnd, dx float64

    fmt.Print("Введите X начальное: ")
    fmt.Scan(&xStart)
    fmt.Print("Введите X конечное: ")
    fmt.Scan(&xEnd)
    fmt.Print("Введите шаг dx: ")
    fmt.Scan(&dx)

    fmt.Println("+-----------+-----------+")
    fmt.Println("|     X     |     Y     |")
    fmt.Println("+-----------+-----------+")

    for x := xStart; x <= xEnd+dx/2; x += dx {
        y := calculateY(x)
        if math.IsNaN(y) {
            fmt.Printf("| %9.4f | %9s |\n", x, "N/A")
        } else {
            fmt.Printf("| %9.4f | %9.4f |\n", x, y)
        }
    }

    fmt.Println("+-----------+-----------+")
}
