# Write your MySQL query statement below
SELECT m.employee_id, m.name,
      count(e.employee_id) AS reports_count,
      ROUND(avg(e.age)) AS  average_age
FROM Employees e
JOIN Employees m
WHERE e.reports_to = m.employee_id
GROUP BY m.employee_id, m.name
ORDER BY m.employee_id;
