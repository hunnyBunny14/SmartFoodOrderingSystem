export default function OrderCard({ order, onCancel }) {
  return (
    <div className={`flex justify-between p-2 mb-2 rounded ${order.priority === 'vip' ? 'bg-red-200' : 'bg-white'}`}>
      <div>
        {order.customer} ordered {order.food} <span className="text-sm text-gray-600">({order.priority})</span>
      </div>
      <button onClick={() => onCancel(order.orderId)} className="text-red-500">Cancel</button>
    </div>
  );
}
