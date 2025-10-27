import { useState } from "react";
import FoodCard from "../components/FoodCard";

export default function Menu() {
  const [foods] = useState([
    { name: "Pizza", price: 250 },
    { name: "Burger", price: 150 },
    { name: "Pasta", price: 200 },
  ]);

  const addToCart = (food) => {
    fetch("http://localhost:5000/add-order", { 
      method: "POST", 
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ customer: "Hunny", food: food.name, priority: "normal" })
    }).then(()=>alert("Order Added!"));
  };

  return (
    <div className="p-4">
      <h2 className="text-2xl font-bold mb-4">Menu</h2>
      <div className="grid grid-cols-1 md:grid-cols-3 gap-4">
        {foods.map((food) => <FoodCard key={food.name} food={food} onAdd={addToCart} />)}
      </div>
    </div>
  );
}
