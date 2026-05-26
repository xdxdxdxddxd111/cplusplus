```kotlin
data class Movie(
    val title: String,
    val genre: String,
    val year: Int,
    val rating: Double,
    val durationMinutes: Int,
    val isAvailable: Boolean
)

data class MovieCard(
    val title: String,
    val info: String
)

fun main() {
    val movies = listOf(
        Movie("Интерстеллар", "Научная фантастика", 2014, 8.6, 169, true),
        Movie("Джокер", "Драма", 2019, 8.4, 122, false),
        Movie("Король Лев", "Мультфильм", 1994, 8.5, 88, true),
        Movie("Дюна", "Научная фантастика", 2021, 8.0, 155, true),
        Movie("Паразиты", "Триллер", 2019, 8.5, 132, false),
        Movie("Ла‑Ла Ленд", "Мюзикл", 2016, 8.0, 128, true),
        Movie("Веном", "Боевик", 2018, 6.7, 112, true)
    )

    println("3. Базовая фильтрация")
    println("Доступные фильмы:")
    movies.filter { it.isAvailable }.forEach { println(it.title) }

    println("\nФильмы с рейтингом > 8.0:")
    movies.filter { it.rating > 8.0 }.forEach { println("${it.title} (${it.rating})") }

    println("\nФильмы после 2020:")
    movies.filter { it.year > 2020 }.forEach { println("${it.title} (${it.year})") }

    println("\nФильмы < 100 минут:")
    movies.filter { it.durationMinutes < 100 }.forEach { println("${it.title} (${it.durationMinutes} мин)") }

    println("\nФильмы жанра Научная фантастика:")
    movies.filter { it.genre == "Научная фантастика" }.forEach { println(it.title) }

    println("\n4. Сортировка")
    println("Фильмы по году выпуска (возрастание):")
    movies.sortedBy { it.year }.forEach { println("${it.title} (${it.year})") }

    println("\nФильмы по рейтингу (убывание):")
    movies.sortedByDescending { it.rating }.forEach { println("${it.title} (${it.rating})") }

    println("\nФильмы по длительности:")
    movies.sortedBy { it.durationMinutes }.forEach { println("${it.title} (${it.durationMinutes} мин)") }

    println("\nТоп‑3 фильма по рейтингу:")
    movies.sortedByDescending { it.rating }.take(3).forEach { println("${it.title} (${it.rating})") }

    println("\n5. Поиск фильма")
    val searchTitle = "Джокер"
    val foundMovie = movies.find { it.title == searchTitle }
    if (foundMovie != null) {
        println("Фильм найден: ${foundMovie.title}, рейтинг: ${foundMovie.rating}")
    } else {
        println("Фильм не найден")
    }

    println("\n6. Проверки через any и all")
    println("Есть ли фильм жанра Триллер: ${movies.any { it.genre == "Триллер" }}")
    println("Есть ли фильм с рейтингом < 5.0: ${movies.any { it.rating < 5.0 }}")
    println("Есть ли недоступный фильм: ${movies.any { !it.isAvailable }}")

    println("Все фильмы имеют рейтинг > 0: ${movies.all { it.rating > 0 }}")
    println("Все фильмы после 1980: ${movies.all { it.year > 1980 }}")
    println("Все фильмы доступны: ${movies.all { it.isAvailable }}")

    println("\n7. Подсчёты через count")
    println("Количество доступных фильмов: ${movies.count { it.isAvailable }}")
    println("Количество фильмов с рейтингом > 8.0: ${movies.count { it.rating > 8.0 }}")
    println("Количество фильмов после 2020: ${movies.count { it.year > 2020 }}")

    val genreCounts = movies.groupBy { it.genre }.mapValues { it.value.size }
    println("\nКоличество фильмов по жанрам:")
    genreCounts.forEach { (genre, count) ->
        println("$genre: $count")
    }

    println("\n8. Группировка через groupBy")
    val groupedByGenre = movies.groupBy { it.genre }
    groupedByGenre.forEach { (genre, movieList) ->
        println("Жанр: $genre")
        println("Количество фильмов: ${movieList.size}")
        println("Фильмы: ${movieList.joinToString { it.title }}")
        println()
    }

    val groupedByYear = movies.groupBy { it.year }
    println("Группировка по годам:")
    groupedByYear.forEach { (year, movieList) ->
        println("$year: ${movieList.joinToString { it.title }}")
    }

    val groupedByAvailability = movies.groupBy { it.isAvailable }
    println("\nГруппировка по доступности:")
    groupedByAvailability.forEach { (isAvailable, movieList) ->
        val status = if (isAvailable) "доступные" else "недоступные"
        println("$status: ${movieList.joinToString { it.title }}")
    }

    println("\n9. Преобразование через map")
    val movieCards = movies.map { movie ->
        MovieCard(
            movie.title,
            "Жанр: ${movie.genre}, рейтинг: ${movie.rating}, год: ${movie.year}"
        )
    }
    movieCards.forEach { println("${it.title} — ${it.info}") }

    println("\n10. Цепочка обработки данных")
    val recommendedTitles = movies
        .filter { it.isAvailable }
        .filter { it.rating > 7.5 }
        .sortedByDescending { it.rating }
        .map { it.title }
    println("Рекомендуемые названия: $recommendedTitles")

    println("\n11. Собственная функция высшего порядка")
    fun filterMovies(
        movies: List<Movie>,
        condition: (Movie) -> Boolean
    ): List<Movie> {
        return movies.filter(condition)
    }

    println("Доступные фильмы: ${filterMovies(movies) { it.isAvailable }.map { it.title }}")
    println("Комедии: ${filterMovies(movies) { it.genre == "Комедия" }.map { it.title }}")
    println("Рейтинг > 8.5: ${filterMovies(movies) { it.rating > 8.5 }.map { it.title }}")
    println("После 2020: ${filterMovies(movies) { it.year > 2020 }.map { it.title }}")
    println("Длительность > 120 мин: ${filterMovies(movies) { it.durationMinutes > 120 }.map { it.title }}")

    println("\n12. Собственная функция обработки рейтинга")
    fun processRating(
        rating: Double,
        operation: (Double) -> Double
    ): Double {
        return operation(rating)
    }

    println("Увеличение рейтинга на 0.2: ${processRating(8.0) { it + 0.2 }}")
    println("Уменьшение рейтинга на 0.5: ${processRating(8.0) { it - 0.5 }}")
    println("Перевод в 5‑балльную систему: ${processRating(8.0) { it / 2 }}")

    println("\n13. Задание повышенной сложности")
    fun analyzeMovies(
        movies: List<Movie>,
        filterCondition: (Movie) -> Boolean,
        sortCondition: (Movie) -> Double
    ): List<Movie> {
        return movies
            .filter(filterCondition)
            .sortedBy(sortCondition)
    }

    val availableSortedByRating = analyzeMovies(
        movies,
        { it.isAvailable },
        { -it.rating }
    )
    println("Доступные фильмы, отсортированные по рейтингу (убывание):")
    println("Доступные фильмы, отсортированные по рейтингу (убывание):")
    availableSortedByRating.forEach { println("${it.title} (${it.rating})") }

    val recentSortedByRating = analyzeMovies(
        movies,
        { it.year > 2020 },
        { -it.rating }
    )
    println("\nФильмы после 2020, отсортированные по рейтингу (убывание):")
    recentSortedByRating.forEach { println("${it.title} (${it.rating})") }

    val shortMoviesSortedByDuration = analyzeMovies(
        movies,
        { it.durationMinutes < 100 },
        { it.durationMinutes }
    )
    println("\nКороткие фильмы (< 100 мин), отсортированные по длительности:")
    shortMoviesSortedByDuration.forEach { println("${it.title} (${it.durationMinutes} мин)") }

    println("\n14. Дополнительное творческое задание")
    val recommendedMovies = movies.filter { movie ->
        movie.isAvailable &&
        movie.rating > 7.5 &&
        movie.durationMinutes < 140 &&
        movie.genre != "Триллер"
    }

    println("Рекомендуемые фильмы:")
    if (recommendedMovies.isEmpty()) {
        println("Нет рекомендованных фильмов.")
    } else {
        recommendedMovies.forEach { movie ->
            println("Рекомендуем: ${movie.title} — рейтинг ${movie.rating}")
        }
    }
}
