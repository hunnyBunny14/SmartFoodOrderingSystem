const express = require("express");
const fs = require("fs");
const cors = require("cors");
const { exec } = require("child_process");
const app = express();
app.use(cors());
app.use(express.json());

app.get("/orders", (req, res) => {
  fs.readFile("orders.json", "utf8", (err, data) => {
    if(err) return res.status(500).send([]);
    res.send(JSON.parse(data));
  });
});

// Add order via C backend
app.post("/add-order", (req, res) => {
  // Optionally call backend.exe with arguments
  // For simplicity, append JSON manually
  const order = { orderId: Date.now(), customer: req.body.customer, food: req.body.food, priority: req.body.priority };
  fs.readFile("orders.json", "utf8", (err, data) => {
    let arr = [];
    if(!err) arr = JSON.parse(data);
    arr.push(order);
    fs.writeFile("orders.json", JSON.stringify(arr, null, 2), () => res.send({ message: "Order added" }));
  });
});

app.post("/cancel-last", (req,res) => {
  exec("backend.exe 2", (err)=> { if(err) return res.status(500).send("Error"); res.send({message:"Cancelled"}); });
});

app.post("/cancel-order/:id", (req,res) => {
  const id = parseInt(req.params.id);
  fs.readFile("orders.json","utf8",(err,data)=>{
    if(err) return res.status(500).send("Error");
    let arr = JSON.parse(data).filter(o=>o.orderId!==id);
    fs.writeFile("orders.json", JSON.stringify(arr,null,2), ()=>res.send({message:"Order cancelled"}));
  });
});

app.listen(5000,()=>console.log("Server running on 5000"));
