# Day 27 Project — Inventory Statistics Engine

## Objective

Extend the Inventory Management System with a statistics component that summarizes the quantities held across product records.

## Functional requirements

The engine must calculate:

- Product count and total units.
- Mean and median quantity.
- All mode values, including ties; report no mode if every quantity occurs once.
- Minimum and maximum quantity.
- Population variance and population standard deviation.

## Input and validation

- Accept between 1 and 10,000 product quantities.
- Reject malformed input and negative quantities.
- Check every allocation.
- Do not read an array element before confirming that it is within bounds.
- Keep the source dataset unchanged when sorting for median or mode.

## Engineering requirements

- Separate input, calculation, and presentation responsibilities in your own implementation.
- Use functions with clear preconditions and return status.
- Explain the difference between population and sample variance.
- Test singleton, even-sized, odd-sized, all-equal, no-mode, and multimodal datasets.
- Compile with C17 and warnings enabled.
- Document the meaning and limitations of each reported statistic.

## Acceptance criteria

The program must produce correct results for the worked dataset in the Day 27 lesson and must reject invalid input without leaking allocated memory. Include a short test report with your submission.
