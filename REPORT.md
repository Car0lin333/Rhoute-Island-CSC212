# Rhoute Island 

## 1. Project Overview 

Team Members 

- Caroline Kelley - <u>caroline.kelley@uri.edu</u> 

- Gianna Quartochi - <u>gianna.quartochi@uri.edu</u> 

- Maggie Fusco - <u>margaret.fusco@uri.edu</u> 

TA or Instructor Consultation 

- Gyanko Yussif, Monday, October 26th, 2:30 PM over Zoom 

GitHub Repository 

- <u>https://github.com/Car0lin333/Rhoute-Island-CSC212</u> 

## 2. Problem 

Finding an efficient route through a road network is a problem that uses technology constantly. These tools are useful in one’s everyday life and day to day routine. For our project, we wanted to take this concept and apply it to something that is relevant to our own lives at the University of Rhode Island. Rhoute Island is a campus route-finding project that uses walking time along with physical distance to determine an efficient route between locations. The intended users are students, faculty, and visitors who want to get from one popular location on campus to another in the least amount of time. For example, a student who has two classes back to back may want to know which route will allow them to get to their next class the fastest. One issue with using distance as the cost of a route edge is that the shortest physical route is not always the fastest walking route. Hills, stairs, and paths are some factors that can take different amounts of time to travel across even if they are similar in distance. By using measured walking times, we can account for some of these differences without having to individually model every factor that affects walking speed. The project models the campus as a weighted graph and compares three search algorithms, breadth-first search (BFS), Dijkstra's algorithm, and A* search. BFS serves as our baseline because it finds a route with the fewest edges, while Dijkstra's and A* consider the cost of traveling along those edges, using longitude, latitude, and the measured walking times. We personally walked the paths from major locations to a few of the nearest points marked, timing ourselves and using the measured times in our project. Due to the high number of buildings on URI’s campus and the amount of time we had to work on this project, we could not get multiple distances from every single possible location on campus. To counter this hindrance, we chose fourteen of the most commonly walked-to locations on campus, such as the farthest locations on every end of campus, and popular locations that had other buildings directly nearby, whether across the street or right next door. The primary data structure studied in this project is a binary min-heap, which allows the weighted search algorithms to prioritize locations efficiently. 

## 3. Design 

For our design, we looked at a map of URI. We chose fourteen popular campus locations and matched each location up with a few other close locations on the list. The locations we chose were: 

- Hope Commons 

- Library 

- White Hall 

- Fascitelli Gym 

- Butterfield Dining Hall 

- Health Services 

- Memorial Union 

- Keaney Lot 

- Quad 

- Fine Arts Center 

- Emporium 

- Fascitelli Engineering 

- Chaffee 

- CBLS 

We timed ourselves walking from these places to a few others listed and put them all in a table. The locations are our vertices, and the paths we walked from location to location were our edges, creating a kind of map we could use in our code to find routes since everything is connected. We decided to time ourselves instead of using measured distance because the campus has many hills, stairs, etc., so edges that are the same distance could take longer to walk. 

The data structure we used was a binary min-heap. A binary min-heap uses a vector, where each node contains an associated vertex and cost. The heap is organized so that the cost of each parent node is less than or equal to the costs of its children. This ensures that the node with the lowest cost will always be located at the root of the heap, which is the first element in the vector, and allows us to find the shortest path. We chose a binary min-heap because our advanced algorithms, A* and Dijkstra, both rely on it to determine which locations or nodes need to be explored next. Using a binary min-heap instead of a binary max-heap allows us to prioritize nodes or routes with the lowest costs. The binary min-heap is used slightly differently within Dijkstra’s algorithm and A* search. In Dijkstra’s algorithm, locations are prioritized based on the total walking time from the starting location to the current location. However, with A*, locations are prioritized based on both the walking time from the starting location and the estimated walking time from the current location to the destination. Although the costs being used by each algorithm are calculated differently, the binary min-heap serves the same purpose of efficiently determining which location should be explored next. Since the element with the lowest cost is located at the root of the heap, the algorithms do not have to search through every element each time we want to find the location with the lowest cost. The key operations of the binary min-heap are insert(), extractMin(), bubbleUp(), and bubbleDown(). The insert() function adds a new node to the heap, extractMin() removes and returns the node with the lowest cost, and the bubbleUp() and bubbleDown() functions are used to reorganize the heap after inserting or removing a node, ensuring that the node with the lowest cost remains at the root. The operation isEmpty() was also included to check if the heap is empty, and an operation counter was included to compare the efficiency of our algorithms. 

The three algorithms we implemented and compared were breadth-first search (BFS), Dijkstra’s algorithm, and A* search. BFS acts as our baseline algorithm because it is a simpler way of finding a route between two locations. BFS uses a queue to explore the graph, starting with the locations that are directly connected to the starting location before moving on to locations that are further away. Although BFS can find the route with the fewest edges, it does not consider the cost of each edge, so a shorter path may take longer. Unlike BFS, Dijkstra’s algorithm considers the cost of each edge when determining which route to take. Dijkstra’s algorithm starts at the selected starting location with a cost of zero and explores the locations connected to it. As each location is explored, the algorithm calculates the total walking time from the starting location to that location. If a route with a lower walking time is found, the cost and previous location are updated. The binary min-heap allows the algorithm to continuously select the location with the lowest added walking time until the destination is reached. This allows Dijkstra’s algorithm to find the route with the shortest total walking time, even if that route contains more edges than the route found by BFS. A* search is similar to Dijkstra’s algorithm, but it also uses a heuristic to estimate the remaining cost from the current location to the destination. For our project, we used the latitude and longitude of each location to calculate the approximate straight-line distance between two locations. We converted the differences into meters and used the Pythagorean theorem to calculate the distance. Since our project uses walking time rather than distance, we then divided the calculated distance by a speed of 3.5 meters per second to get an estimated walking time in seconds. We chose this speed because it was slightly faster than the fastest walking speed observed in our collected data. The purpose of using a faster speed was to avoid overestimating the amount of time it would take to reach the destination. By adding this estimated walking time to the actual walking time from the starting location to the current location, A* is able to prioritize locations that are more likely to lead to an efficient route to the destination. Unlike Dijkstra’s algorithm, which prioritizes locations based only on their accumulated cost, A* also takes into consideration where the destination is in relation to the current location. This can allow A* to reach the destination without having to explore as many locations that may not be relevant to the final route. 

By implementing all three algorithms using the same graph and walking-time data, we are able to compare how each algorithm approaches finding a route between two locations on campus. We can compare not only the total walking time of the routes produced, but also the execution time, the number of vertices explored, and the number of operations performed by each algorithm. This allows us to determine whether using more advanced algorithms and a binary min-heap is more efficient and accurate compared to a simpler algorithm such as BFS. 

## 4. Analysis 

We looked at the time and space complexities of our binary min-heap and the three algorithms to determine the efficiency of each algorithm. Within the complexities, V represents the number of vertices and E represents the number of edges. The time complexity of insert(), extractMin(), bubbleUp(), and bubbleDown() is Θ(log n), with insertion being amortized, because the height of a binary heap is logarithmic. Rather than searching through every element, we only have to move through the levels of the heap. The time complexity of isEmpty() is Θ(1). The space complexity of the heap is Θ(n) because each element is stored within a vector. BFS has a time complexity of Θ(V + E) because, in the worst case, it has to explore every vertex and edge. Its auxiliary space complexity is Θ(V) because it uses a queue and keeps track of visited and previous nodes. Although BFS has a lower time complexity than the other 

algorithms, it does not take walking time into consideration, instead, it only considers the number of edges. Dijkstra’s algorithm has a time complexity of Θ((V + E) log V) because it uses a binary min-heap while exploring vertices and edges. Its auxiliary space complexity is Θ(V + E). Although Dijkstra’s requires additional operations compared to BFS, it is able to find the route with the lowest total walking time. A* has a worst-case time complexity of Θ((V + E) log V) and an auxiliary space complexity of Θ(V + E). The heuristic has a time complexity of Θ(1) because it performs a fixed number of calculations. A* has the shortest execution time, but Dijkstra is more accurate. 

## 5. Evaluation 

To evaluate the efficiency of our project, we compared BFS, Dijkstra’s algorithm, and A* search across eight different routes around campus, using BFS as our baseline. We compared four different measurements: walking time, vertices explored, queue and heap operations, and execution time. 

### **Walking Times** 



<!-- Start of picture text -->
800<br>600<br>BFS<br>Time<br>400 Dijkstra<br>A*<br>Walking<br>200<br>1 -> Fine Arts CenterCBLS -> Memorial UnionFascite l i Engineering -> White HaHealth Services ->Fine Arts CenterHope Commons -> E l Hope Co m poriummons -> White HaKeaney Lot -> EmporiumKeaney Lot -> Fine Arts Center l<br><!-- End of picture text -->

Dijkstra’s and A* produced faster or equally fast walking routes compared to BFS. The average walking time for BFS was 504.8 seconds, while both Dijkstra’s and A* had an average of 459.9 seconds. The largest difference was between Fascitelli Engineering and White Hall, where using A* and Dijkstra saved 250 seconds, over four minutes of walking time. 

### **Vertices Explored** 



<!-- Start of picture text -->
10<br>5<br>Vertices Explored<br>0<br>-> Fine Arts CenterCBLS -> Memorial UnionFascite l i Engineering -> White HaHealth Services ->Fine Arts CenterHope Commons -> Emporium l HopeCommons -> White HKeaney Lot -> EmporiumKe ney Lot -> Fine Arts Center al<br><!-- End of picture text -->



<!-- Start of picture text -->
BFS<br>Dijkstra<br>A*<br><!-- End of picture text -->

A* explored an average of 8.6 vertices, compared to 11.5 for Dijkstra’s and 10.8 for BFS. These results matched expectations because the heuristic used in A* allows the algorithm to prioritize locations based on their estimated walking time to the destination. 

### **Queue/Heap Operations** 



<!-- Start of picture text -->
30<br>20<br>BFS<br>Dijkstra<br>A*<br>Operations<br>10<br>0<br>> Fine Arts CenterCBLS -> Memorial UnionFascite l i Engineering -> White HaHealth Services ->Fine Arts CenterHope Commons -> Emporium l HopeCommons -> White HKeaney Lot -> EmporiumKe ney Lot -> Fine Arts Center al<br>BFS performed the fewest operations on average at 23.8, followed by A* at 25.1 and Dijkstra’s at<br>29.5. Although A* and Dijkstra’s both use a binary min-heap, A* required fewer operations on average<br>because it explored fewer vertices. Since Dijkstra explored more nodes, it allowed for more accurate<br>results than when using an estimate.<br><!-- End of picture text -->

### **Execution Time** 



<!-- Start of picture text -->
10.0<br>7.5<br>BFS<br>5.0 Dijkstra<br>A*<br>Exec Time (us)<br>2.5<br>0.0<br>-> Fine Arts CenterCBLS -> Memorial UnionFascite l i Engineering -> White HaHealth Services ->Fine Arts CenterHope Commons -> E l Hope Co m poriummons -> White HaKeaney Lot -> EmporiumKeaney Lot -> Fine Arts Center l<br><!-- End of picture text -->

There was not a significant difference in the measured execution times of our three algorithms. BFS had an average execution time of 7.5 microseconds, followed by A* at 7.9 microseconds and Dijkstra’s at 8.1 microseconds. This small difference could be due to our graph only containing fourteen vertices. 

Dijkstra and A* both outperform BFS. A* and Dijkstra are faster and aim for less walking time instead of fewer edges, unlike how BFS does not consider less time and only focuses on less edges, making it less efficient. Dijkstra takes the longest to execute but accurately gets the least walking time, A* is efficient and uses an estimate to create semi-accurate results, creating a good balance between Dijkstra and BFS, since it is always at least close enough. BFS uses a queue, which is slower than a binary min-heap, and a binary min-heap is more accurate.  If we wanted to improve our project, we could improve the UI and ask for implementation instead of having to go straight into the code to change the vertices a user would want to travel to and from. We would also have been able to create a map of campus if we had more time. When testing them all to find which algorithm is better, we could have gotten more test data by trying out more locations and essentially creating a bigger map. Testing an algorithm would have been more accurate if we had tested using a bigger map. Out of all three algorithms, Dijkstra’s is best. Dijkstra is always correct and more efficient than BFS. Although it is slower than A*, A* is an estimate while Dijkstra is exact. 

## 6. AI Usage 

AI tools, specifically ChatGPT, were used throughout the project. Research was done to learn about A* and Dijkstra’s algorithm, and AI was used to expand on each topic and answer questions we may have had about the algorithms. Since we were not previously familiar with these algorithms, AI helped us gain a better understanding of how each algorithm works, the similarities and differences between them, and how they could be implemented into our project. AI was also useful in helping us understand how the binary min-heap works alongside these algorithms and why it is an efficient data structure to use when determining which node should be explored next. With any errors we might have had, we ran it through ChatGPT to see what could be fixed to make the code run smoothly. This was especially helpful when we were unsure of what was causing an error or why a specific section of code was not working as intended. Rather than just fixing the error, we were also able to ask ChatGPT to explain why the error was occurring, so we could avoid doing something similar in the future, and how the suggested changes would affect the rest of our code. We used AI to help create the graph that would be used, and also help create code for writing the information to a CSV file. Although all of the walking times between locations were collected by our group, AI helped us organize this information into a format that could be used by our program. It helped us interpret the tables of destinations and times we collected when we struggled to figure out what to do next. This made it easier for us to represent the different locations around campus, the edges between them, and the walking times associated with each edge. If we needed help explaining specific lines of code, ChatGPT also helped put it into words. This was especially useful when working with sections of code that were more complicated or involved concepts that we were not as familiar with. We were able to ask AI to break down specific functions into smaller sections and explain what each section was responsible for, allowing us to create more specific notes in the code. This helped us better understand how the different parts of our code worked together and how they contributed to the overall project. AI was also used to help us understand the different ways in which we could compare the efficiency of our three algorithms. Specifically, AI helped with refining the A* heuristic function, providing a better walking speed. This included looking at the time and space complexities of each algorithm, as well as understanding why certain algorithms may explore more nodes or require more operations than others. Not every suggestion made by AI was the best thing to use for our specific project, so we had to go through every time we used it and decide whether its suggestions were what we wanted to do or how we wanted to go about things. AI was used as an additional resource to ask questions we could not simply google, assist with debugging, and help us apply both the concepts that we learned throughout CSC212 and the advanced data structures that we separately researched for this project. For the report, AI was used to help find time complexities of each main operation and describe why they are the time and space complexities that they are. We were able to utilize it for any specific questions we had. 

## 7. Contributions 

Caroline Kelley 

- Came up with the project idea. 

- Worked on the proposal. 

- Met with the TA over the proposal. 

- Created the GitHub 

- Handled the GitHub commits and pushed all the code through. 

- Proofread the code and worked on every algorithm’s code, the main code, the README, and the HTML file. 

- Added notes to the code lines. 

- Helped select campus locations. 

- Timed the walking speeds on campus from each location. 

- Put the walking speeds into a table. 

- Wrote the report and proofread it. 

- Turned everything in. 

- Presented the introduction section. 

- Created the slideshow. 

- Answered presentation questions. 

### Maggie Fusco 

- Worked on the proposal. 

- Helped select campus locations. 

- Worked on every algorithm’s code and helped create the HTML results file. 

- Helped add notes to the code lines. 

- Wrote the report. 

- Tested and debugged the code. 

- Proofread the slideshow 

- Presented the results section of the project. 

- Answered project questions. 

### Gianna Quartochi 

- Worked on the proposal. 

- Helped select campus locations. 

- Worked on every algorithm’s code and helped create the README file. 

- Helped add notes to the code lines. 

- Helped integrate the walking speeds into the code. 

- Proofread the slideshow 

- Wrote the report. 

- Presented the algorithms section of the project. 

- Answered project questions. 

