import { useEffect, useState } from "react";
import OrderCard from "../components/OrderCard";

export default function Cart() {
  const [cart, setCart] = useState([]);

  const fetchCart = () => {
    fetch("http://localhost:5000/orders")
      .then(res => res.json())
      .then(data => setCart(data));
  };

  const cancelOrder = (id) => {
    fetch(`http://localhost:5000/cancel-order/${id}`, { method: "POST" })
      .then(() => fetchCart());
  };

  useEffect(() => { fetchCart(); }, []);

  return (
    <div className="p-4">
      <h2 className="text-2xl font-bold mb-4">Your Cart 🛒</h2>
      {cart.length === 0 ? <p>No items in cart yet.</p> : cart.map((order) => (
        <OrderCard key={order.orderId} order={order} onCancel={cancelOrder} />
      ))}
      {cart.length > 0 && <button onClick={() => fetch("http://localhost:5000/cancel-last", { method: "POST" }).then(()=>fetchCart())} className="mt-4 bg-red-500 text-white px-4 py-2 rounded">Undo Last</button>}
    </div>
  );
}
