#include "ofApp.h"
#include <cctype>
#include <cstdlib>
#include <sstream>

void ofApp::setup() {
	ofSetWindowTitle("Film Finder");
	ofBackground(20, 24, 35);
	ofSetFrameRate(60);
	headingFont.load("C:/Windows/Fonts/segoeuib.ttf", 28);
	titleFont.load("C:/Windows/Fonts/segoeuib.ttf", 16);
	bodyFont.load("C:/Windows/Fonts/segoeui.ttf", 12);
	smallFont.load("C:/Windows/Fonts/segoeui.ttf", 10);

	const char * key = std::getenv("TMDB_API_KEY");
	apiKey = key ? key : "";

	searchQuery = "";
	currentPage = 0;
	moviesPerPage = 3;

	statusMessage = "Enter a movie name and press ENTER.";
}

void ofApp::update() {
}

void ofApp::draw() {

	ofSetColor(255, 255, 255);
	headingFont.drawString("FILM FINDER", 50, 50);
	bodyFont.drawString("Search for your favourite movies", 50, 80);
	

	// Search bar
	if (searchFocused) {
		ofSetColor(100, 200, 255);
	} else {
		ofSetColor(65, 75, 95);
	}

	ofDrawRectangle(48, 108, 704, 49);

	if (searchFocused) {
		ofSetColor(45, 65, 90);
	} else {
		ofSetColor(35, 45, 60);
	}
	ofDrawRectangle(50, 110, 700, 45);

	// Search text and placeholder
	if (searchQuery.empty() && !searchFocused) {
		ofSetColor(150, 160, 180);
		bodyFont.drawString("Enter a movie name...", 65, 140);
	} else {
		ofSetColor(255, 255, 255);
		titleFont.drawString(searchQuery, 65, 140);
	}

	// Blinking cursor
	if (searchFocused && ofGetElapsedTimeMillis() % 1000 < 500) {
		float cursorX = 65 + titleFont.stringWidth(searchQuery);
		ofSetColor(100, 200, 255);
		ofDrawRectangle(cursorX + 3, 120, 2, 24);
	}
	
	

	
	
	// Search button
	bool searchHover = (ofGetMouseX() >= 770 && ofGetMouseX() <= 950 && ofGetMouseY() >= 110 && ofGetMouseY() <= 155);

	if (searchHover && ofGetMousePressed(0)) {
		ofSetColor(23, 74, 117);
	} else if (searchHover) {
		ofSetColor(54, 143, 204);
	} else {
		ofSetColor(40, 110, 170);
	}
	ofDrawRectangle(770, 110, 180, 45);

	ofSetColor(255, 255, 255);
	titleFont.drawString("Search", 825, 140);
	// Search status
	ofSetColor(100, 200, 255);
	bodyFont.drawString(statusMessage, 50, 190);

	int totalMovies = static_cast<int>(movieResults.size());

	int totalPages = (totalMovies + moviesPerPage - 1)
		/ moviesPerPage;

	int startIndex = currentPage * moviesPerPage;
	int endIndex = startIndex + moviesPerPage;

	if (endIndex > totalMovies) {
		endIndex = totalMovies;
	}

	int y = 210;

	// Display movies on the current page
	for (int i = startIndex; i < endIndex; i++) {

		string title = movieResults[i]["title"].asString();
		string releaseDate = movieResults[i]["release_date"].asString();
		string overview = movieResults[i]["overview"].asString();

		if (releaseDate.empty()) {
			releaseDate = "Not available";
		}

		if (overview.empty()) {
			overview = "No plot description available.";
		}

		// Movie card background
		ofSetColor(32, 39, 53);
		ofDrawRectangle(50, y, 900, 145);

		// Movie title
		ofSetColor(255, 255, 255);
		titleFont.drawString(title, 65, y + 25);

		// Release date
		ofSetColor(100, 200, 255);
		bodyFont.drawString("Release date: " + releaseDate,
			65, y + 45);
			

		// Plot summary
		ofSetColor(190, 200, 215);
		bodyFont.drawString("Plot summary:", 65, y + 65);

		std::istringstream words(overview);
		string word;
		string line;

		int lineY = y + 85;
		int linesDrawn = 0;

		while (words >> word) {

			if (bodyFont.stringWidth(line + " " + word) > 850) {

				if (linesDrawn == 3) {
					bodyFont.drawString(line + "...", 65, lineY);
					line = "";
					break;
				}

				bodyFont.drawString(line, 65, lineY);
				lineY += 16;
				linesDrawn++;
				line = word;

			} else {

				if (!line.empty()) {
					line += " ";
				}

				line += word;
			}
		}

		if (!line.empty()) {
			bodyFont.drawString(line, 65, lineY);
		}

		y += 155;
	}

	// Navigation buttons
	if (totalMovies > 0) {

		// Previous button
		bool previousHover = (ofGetMouseX() >= 50 && ofGetMouseX() <= 200 && ofGetMouseY() >= 690 && ofGetMouseY() <= 730);

		if (currentPage == 0) {
			ofSetColor(55, 60, 70);
		} else if (previousHover && ofGetMousePressed()) {
			ofSetColor(20, 70, 120);
		} else if (previousHover) {
			ofSetColor(65, 150, 220);
		} else {
			ofSetColor(40, 110, 170);
		}
		
			
		
			
		

		ofDrawRectangle(50, 690, 150, 40);

		ofSetColor(255, 255, 255);
		bodyFont.drawString("< Previous", 80, 715);

		// Page number
		ofSetColor(190, 200, 215);

		string pageText = "Page "
			+ ofToString(currentPage + 1)
			+ " of "
			+ ofToString(totalPages);

		bodyFont.drawString(pageText, 450, 715);

		// Next button
		bool nextHover = (ofGetMouseX() >= 800 && ofGetMouseX() <= 950 && ofGetMouseY() >= 690 && ofGetMouseY() <= 730);

		if (currentPage + 1 >= totalPages) {
			ofSetColor(55, 60, 70);
		} else if (nextHover && ofGetMousePressed()) {
			ofSetColor(20, 70, 120);
		} else if (nextHover) {
			ofSetColor(65, 150, 220);
		} else {
			ofSetColor(40, 110, 170);
		}
		
			
		
			
		

		ofDrawRectangle(800, 690, 150, 40);

		ofSetColor(255, 255, 255);
		bodyFont.drawString("Next >", 850, 715);
	}
}

void ofApp::searchMovies() {

	movieResults.clear();
	currentPage = 0;

	if (searchQuery.empty()) {
		statusMessage = "Please enter a movie name.";
		return;
	}

	if (apiKey.empty()) {
		statusMessage = "API key missing.";
		return;
	}

	string query = "";

	// Encode search query
	for (unsigned char c : searchQuery) {

		if (std::isalnum(c) || c == '-' || c == '_' || c == '.') {

			query += c;

		} else {

			const char * hex = "0123456789ABCDEF";

			query += '%';
			query += hex[c >> 4];
			query += hex[c & 15];
		}
	}

	string url = "https://api.themoviedb.org/3/search/movie?api_key="
		+ apiKey + "&query=" + query;

	ofxJSONElement json;

	if (json.open(url) && json["results"].isArray()) {

		movieResults = json["results"];

		if (movieResults.size() > 0) {

			statusMessage = "Movies retrieved: "
				+ ofToString(movieResults.size())
				+ " | Use Previous and Next to browse.";

		} else {

			statusMessage = "No movies found.";
		}

	} else {

		statusMessage = "API error. Check your API key and connection.";
	}
}

void ofApp::keyPressed(int key) {
	if (!searchFocused) {
		return;
	}
	if (key == OF_KEY_RETURN) {

		searchMovies();

	} else if (key == OF_KEY_BACKSPACE) {

		if (!searchQuery.empty()) {
			searchQuery.pop_back();
		}

	} else if (key >= 32 && key <= 126) {

		searchQuery += static_cast<char>(key);
	}
}

void ofApp::keyReleased(int key) {
}

void ofApp::mouseMoved(int x, int y) {
}

void ofApp::mouseDragged(int x, int y, int button) {
}

void ofApp::mousePressed(int x, int y, int button) {
	// Search bar focus
	searchFocused = (x >= 50 && x <= 750 && y >= 110 && y <= 155);
	// Search button clicked
	if (x >= 770 && x <= 950 && y >= 110 && y <= 155) {
		searchMovies();
		return;
	}
	int totalMovies = static_cast<int>(movieResults.size());

	int totalPages = (totalMovies + moviesPerPage - 1)
		/ moviesPerPage;

	if (totalMovies == 0) {
		return;
	}

	// Previous button clicked
	if (x >= 50 && x <= 200 && y >= 690 && y <= 730) {

		if (currentPage > 0) {
			currentPage--;
		}
	}

	// Next button clicked
	if (x >= 800 && x <= 950 && y >= 690 && y <= 730) {

		if (currentPage + 1 < totalPages) {
			currentPage++;
		}
	}
}

void ofApp::mouseReleased(int x, int y, int button) {
}

void ofApp::mouseEntered(int x, int y) {
}

void ofApp::mouseExited(int x, int y) {
}

void ofApp::windowResized(int w, int h) {
}

void ofApp::gotMessage(ofMessage msg) {
}

void ofApp::dragEvent(ofDragInfo dragInfo) {
}
