 # CS212 Data Structures Project – Test Cases

## Project 149: Custom Printing Order Workshop

This file contains the test cases performed by all team members to verify that the project works correctly.
### Testing Table

| # | Part | Test Case | Input | Expected Output | Actual Output | Status |
|---|---|---|---|---|---|---|
| 1 | Search | Search for existing material | Search for "Mug" | Material found: Mug | Material found: Mug | Pass |
| 2 | Search | Search for non-existing material | Search for "Shoes" | Material not found | Material not found | Pass |
| 3 | Search | Search in a one-node linked list | Search for "T-shirt" | Material found: T-shirt | Material found: T-shirt | Pass |
| 4 | Search | Search using an empty name | Search for "" | Material not found | Material not found | Pass |
| 5 | Search | Search in an empty linked list | Empty list, search for "Mug" | Material not found | Material not found | Pass |
### Testing Categories

- **Normal Testing:** Searching for an existing and non-existing material.
- **Boundary Testing:** Searching in a linked list containing one node or no nodes.؛
- **Invalid Input Testing:** Will include invalid values and inputs when tested.

### Notes

- All five Search test cases were executed successfully.
- All actual outputs matched the expected outputs.
- Additional test cases from other team members will be added after integration.