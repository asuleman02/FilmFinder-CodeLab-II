
# FilmFinder – CodeLab II

## Project Overview

FilmFinder is a data-driven desktop application developed for the CodeLab II module. It allows users to search for movies and retrieve real-time movie information using The Movie Database (TMDB) API.

The application is developed using C++, openFrameworks and the ofxJSON addon.

## Features

- Interactive graphical user interface.
- Movie search using the TMDB API.
- Movie titles, release dates and plot summaries.
- Multiple movie search results.
- Previous and Next navigation buttons.
- Three movie results displayed per page.
- Input validation and API error handling.
- Secure API key configuration using an environment variable.

## Technologies Used

- C++
- openFrameworks
- ofxJSON
- TMDB API
- JSON
- Visual Studio 2026
- Git and GitHub

## Project Structure

- `src/main.cpp` – Application entry point.
- `src/ofApp.cpp` – Application logic and interface.
- `src/ofApp.h` – Class declarations and variables.
- `addons.make` – Required openFrameworks addons.
- `FilmFinder.sln` – Visual Studio solution.

## Installation and Setup

1. Install Visual Studio with Desktop Development with C++.
2. Download and extract openFrameworks.
3. Install ofxJSON inside the openFrameworks addons folder.
4. Clone or download this repository.
5. Place the project inside the openFrameworks apps/myApps folder.
6. Configure the TMDB API key.
7. Open FilmFinder.sln in Visual Studio.
8. Build and run the application.

If required, regenerate the project using the openFrameworks Project Generator with ofxJSON selected.

## API Configuration

A valid TMDB API key is required to retrieve movie information.

Create a Windows user environment variable named:

`TMDB_API_KEY`

Set its value to your personal TMDB API key and restart Visual Studio.

The API key is not included in this repository for security reasons.

## How to Use

1. Launch the application.
2. Enter a movie name in the search field.
3. Press Enter to retrieve movie information.
4. View the search results.
5. Use the Previous and Next buttons to browse results.

## References

- openFrameworks: https://openframeworks.cc/
- TMDB: https://www.themoviedb.org/
- TMDB API: https://developer.themoviedb.org/
- GitHub: https://github.com/

This product uses the TMDB API but is not endorsed or certified by TMDB.

## Author

Amir Suleman

CodeLab II – Data Driven Application

Developed for educational and academic purposes.
